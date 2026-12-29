// A source association describes a time interval, not a year-by-year census.
// Stage all records before publishing any. Keep the original period windows.
if (fs::exists(dataRoot / L"settlement-index.tsv")) {
    struct Candidate {
        Str id, title, aliases, accuracy;
        double x, y;
        vector<Occupation> phases;
        vector<pair<int, int>> original;
    };
    vector<Candidate> batch;
    try {
        set<Str> identifiers;
        rows(L"settlement-index.tsv", 8, [&](const auto& a) {
            Candidate c;
            c.id = a[0];
            c.title = a[1];
            c.aliases = a[2];
            c.x = stod(a[3]);
            c.y = stod(a[4]);
            c.accuracy = a[7];
            ensure(!c.id.empty() && c.id.find_first_not_of(L"0123456789") == Str::npos &&
                       identifiers.insert(c.id).second && !c.title.empty() && abs(c.x) <= 180 &&
                       abs(c.y) <= 90 && stod(c.accuracy) > 0 && stod(c.accuracy) <= 100 &&
                       find(L"settlement-pleiades-" + c.id) < 0,
                   "Settlement fields");
            auto intervals = [](Str dates) {
                vector<pair<int, int>> out;
                wistringstream input(dates);
                Str range;
                while (getline(input, range, L';')) {
                    wistringstream pairIn(range);
                    int first, last;
                    wchar_t comma, extra;
                    ensure((pairIn >> first >> comma >> last) && comma == L',' && !(pairIn >> extra) &&
                               first <= last && first && last,
                           "Settlement dates");
                    out.emplace_back(first, last);
                }
                ensure(!out.empty(), "Missing settlement dates");
                return out;
            };
            c.original = intervals(a[6]);
            auto windows = intervals(a[5]);
            vector<pair<int, int>> merged;
            auto sorted = c.original;
            sort(sorted.begin(), sorted.end());
            for (auto [a, b] : sorted) {
                a = max(-1000, a);
                b = min(500, b);
                if (b < a)
                    continue;
                if (!merged.empty() &&
                    (a <= merged.back().second + 1 || (a == 1 && merged.back().second == -1)))
                    merged.back().second = max(merged.back().second, b);
                else
                    merged.emplace_back(a, b);
            }
            ensure(merged == windows, "Display dates disagree with source");
            for (auto [a, b] : windows) {
                int sample = (a + b) / 2;
                if (!sample)
                    sample = a;
                c.phases.push_back({a, b, 3, sample, L"Source period", L"", L"", L"", 0, false});
            }
            batch.push_back(move(c));
        });
        ensure(batch.size() == 4438, "Incomplete settlement index");
    } catch (const exception&) {
        batch.clear();
    }
    size_t start = settlements.size();
    for (auto& c : batch) {
        // The source combines the earlier mound and a later town to its north.
        // The two curated entries below keep the Melitene key and the two locations.
        if (c.id == L"629040") continue;
        // Survey labels are search aids. Do not print serials as place names.
        Str query = c.title + L"|" + c.aliases + L"|Pleiades";
        auto tail = c.title.find_last_of(L' ');
        if (c.title.size() > 1 && (c.title[0] == 'K' || c.title[0] == 'U') && iswdigit(c.title[1]))
            c.title = L"Settlement site";
        else if (tail != Str::npos && c.title.find_first_not_of(L"0123456789IV", tail + 1) == Str::npos)
            c.title.resize(tail);
        Str aliases, alias;
        wistringstream names(c.aliases);
        while (getline(names, alias, L'|')) {
            auto cut = alias.find_last_of(L' ');
            if (alias.find(L"Site ") != Str::npos ||
                (cut != Str::npos && alias.find_first_not_of(L"0123456789", cut + 1) == Str::npos))
                continue;
            if (!aliases.empty())
                aliases += L"|";
            aliases += alias;
        }
        site(L"pleiades-" + c.id, L"P" + c.id, c.title, aliases, query, c.x, c.y,
             L"A settlement site recorded by Pleiades. The index name identifies the location for lookup. The "
             L"dated evidence need not imply continuous occupation.",
             move(c.phases), {{L"Pleiades · CC BY 3.0", L"https://pleiades.stoa.org/places/" + c.id}});
        auto& s = settlements.back();
        s.imported = true;
        s.accuracy = c.accuracy;
        s.periods = move(c.original);
    }
    // Pair close references without combining identities or moving a point.
    vector<int> order;
    for (int i = int(start); i < int(settlements.size()); ++i)
        order.push_back(i);
    auto entry = [&](int i) -> const Entry& { return all[settlements[i].entry]; };
    sort(order.begin(), order.end(), [&](int i, int j) { return entry(i).y < entry(j).y; });
    for (int i = 0; i < int(order.size()); ++i) {
        auto& a = entry(order[i]);
        for (int j = i + 1; j < int(order.size()); ++j) {
            auto& b = entry(order[j]);
            if (b.y - a.y > .00091)
                break;
            if (111195 * hypot((a.x - b.x) * cos((a.y + b.y) * .00872664626), a.y - b.y) >= 100)
                continue;
            auto& s = settlements[order[i]];
            auto& t = settlements[order[j]];
            s.neighbour = t.neighbour = true;
            connect(s.entry, t.entry);
        }
    }
}
