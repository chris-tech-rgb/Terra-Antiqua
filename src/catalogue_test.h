#pragma once
// Exercise through client coordinates. No live settings, activation or saved search.
void verifyCatalogue(fs::path root) {
    fs::create_directories(root);
    ofstream out(root / L"checks.txt");
    auto test = [&](bool ok, const char* label) {
        out << (ok ? "PASS " : "FAIL ") << label << endl;
        ensure(ok, label);
    };
    auto draw = [&](Str name = L"") {
        if (name.empty())
            frame();
        else
            frame(root / (name + (chinese ? L"-zh.png" : L"-en.png")));
        ensure(!ui.cueOverflow, "Shortcut does not fit");
    };
    auto locate = [&](int id) {
        for (auto& b : ui.buttons)
            if (b.action == id && b.h >= 5)
                return b;
        out << "Missing action " << id << " while at " << ui.pageState.id << endl;
        throw runtime_error("Expected catalogue action");
    };
    auto click = [&](int id, Str name = L"") {
        auto b = locate(id);
        int x = int((b.x + b.w / 2) * ui.scale), y = int((b.y + b.h / 2) * ui.scale);
        ui.down(x, y, false);
        ui.up(x, y);
        draw(name);
    };
    auto absent = [&](int id) {
        return none_of(ui.buttons.begin(), ui.buttons.end(), [&](auto& b) { return b.action == id; });
    };
    const int land = directory.find(L"reading-eurasia"), west = directory.find(L"marine-2"),
              east = directory.find(L"marine-3"), mountains = directory.find(L"region-714"),
              river = directory.find(L"river-66");
    test(min({land, west, east, mountains, river}) >= 0, "Mainland, two oceans, mountains and river present");
    for (bool zh : {false, true}) {
        ui.changeLanguage(zh, false);
        ui.bookOpen = false;
        ui.pageState = {};
        ui.previousPages.clear();
        ui.nextPages.clear();
        ui.testDpi = 1;
        ensure(SetWindowPos(gfx.hwnd, nullptr, 0, 0, 1366, 768, SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOZORDER) !=
                   FALSE,
               "Test client");
        ui.bookArticle(land);
        draw(L"eurasia");
        test(absent(UI::BookLocate) && absent(UI::BookEntry + mountains),
             "No mainland marker or unrelated link");
        auto pose = state.camera;
        int year = state.year;
        bool march = state.march;
        for (int sea : {west, east}) {
            auto b = locate(UI::BookEntry + sea);
            test(b.w > 12 && b.y > ui.bookY, "Body text is a real link");
            click(UI::BookEntry + sea, sea == west ? L"atlantic" : L"pacific");
            test(ui.pageState.id == sea && state.camera.x == pose.x && state.camera.y == pose.y &&
                     state.camera.dist == pose.dist && state.year == year && state.march == march,
                 "Open an ocean without moving the globe");
            click(UI::BookBack);
            test(ui.pageState.id == land, "Return to the same article");
        }
        ui.changeLanguage(!zh, false);
        draw();
        test(ui.pageState.id == land && !absent(UI::BookEntry + west) && !absent(UI::BookEntry + east),
             "Same links after a language change");
        ui.changeLanguage(zh, false);
        int uralRiver = directory.find(L"river-111");
        ui.bookArticle(uralRiver);
        draw(L"headwaters");
        click(UI::BookEntry + mountains);
        test(ui.pageState.id == mountains, "River headwaters lead to the Ural Mountains");
        click(UI::BookEntry + uralRiver);
        test(ui.pageState.id == uralRiver && state.year == year && state.camera.dist == pose.dist,
             "Return from mountain range through the river link");
        ui.bookArticle(directory.find(L"river-4"));
        draw();
        ui.pageState.scroll = ui.bookMax;
        draw();
        ui.bookArticle(mountains);
        draw(L"urals");
        click(UI::BookBack);
        test(ui.pageState.scroll > 0, "Return to a scrolled article");
        ui.pageState = {};
        ui.previousPages.clear();
        ui.nextPages.clear();
        ui.rebuildBook();
        draw(L"subjects");
        test(ui.children[UI::Root].size() == 6, "Geography, evidence, changes and map key guide");
        vector<int> seen(directory.all.size());
        int leaves = 0;
        for (int b = 0; b < UI::BranchCount; ++b) {
            int sum = 0;
            for (int item : ui.children[b]) {
                if (item >= UI::BookGroup) {
                    sum += ui.branchTotals[item - UI::BookGroup];
                    continue;
                }
                ++leaves;
                ui.bookAction(item);
                int k = item - UI::BookCategory;
                ensure(ui.currentBranch() == b && ui.bookRows.size() == size_t(ui.facetTotals[k]) &&
                           !ui.bookRows.empty(),
                       "Facet totals and path");
                for (int id : ui.bookRows)
                    ++seen[id];
                sum += int(ui.bookRows.size());
                out << "Branch " << b << " facet " << k << " rows " << ui.bookRows.size() << endl;
            }
            out << "Total " << b << " " << sum << endl;
            ensure(sum == ui.branchTotals[b], "Folder totals");
        }
        test(all_of(seen.begin(), seen.end(), [](int value) { return value == 1; }),
             "Every article reached exactly once through subject leaves");
        out << leaves << " nonempty leaves, " << seen.size() << " articles" << endl;
        ui.bookAction(UI::BookIndex);
        draw();
        for (auto b : {UI::EvidenceSources, UI::Changes, UI::Human, UI::Regional, UI::MapConcepts}) {
            click(UI::BookGroup + b, L"branch-" + to_wstring(b));
            click(ui.children[b].front());
            click(UI::BookEntry + ui.bookRows.front());
            click(UI::BookBack);
            click(UI::BookParent);
            test(ui.pageState.id == -1 && ui.pageState.branch == b,
                 "Return to the parent of a non-physical list");
            click(UI::BookParent);
        }
        click(UI::BookGroup + UI::Physical, L"physical");
        click(UI::BookGroup + UI::Drainage, L"water");
        click(UI::BookCategory + 3, L"rivers");
        ui.pageState.scroll = floor(ui.bookMax * .54f);
        draw();
        float previous = ui.pageState.scroll;
        int first = ui.bookRows[int(previous / 79) + 1];
        click(UI::BookEntry + first);
        click(UI::BookBack);
        test(ui.pageState.scroll == previous && ui.currentFacet() == 3, "Deep path and list position restored");
        click(UI::BookSearch);
        Str query = zh ? directory.all[river].zh : L"Yellow River";
        for (auto c : query)
            ui.character(c);
        draw(L"filter");
        test(count(ui.bookRows.begin(), ui.bookRows.end(), river) == 1, "In-category name match");
        click(UI::BookEntry + river, L"yellow");
        test(ui.pageState.id == river, "Open river through a physical subfolder");
        click(UI::BookBack);
        test(ui.pageState.category == 3 && ui.pageState.query == query, "Search scope and term restored");
        test(ui.bookKey('F', true) && ui.edit == UI::BookEdit && ui.pageState.category == -1,
             "Global search from scoped results");
        for (auto c : Str(zh ? L"Urals" : directory.all[mountains].zh))
            ui.character(c);
        draw(L"global");
        test(count(ui.bookRows.begin(), ui.bookRows.end(), mountains) == 1,
             "Bilingual global lookup finds the original record");
        click(UI::BookBack);
        test(ui.pageState.category == 3 && ui.pageState.query == query,
             "History restored the previous filtered leaf");
        click(UI::BookForward);
        test(ui.pageState.category == -1, "Forward returns to global scope");
        click(UI::BookIndex);
        click(UI::BookGroup + UI::Physical);
        click(UI::BookGroup + UI::Offshore);
        ui.pageState.scroll = ui.bookMax;
        draw(L"seabed");
        auto last = ui.children[UI::Offshore].back();
        click(last);
        click(UI::BookBack);
        test(ui.pageState.scroll == ui.bookMax && ui.currentBranch() == UI::Offshore,
             "Last subcategory restores scroll");
        click(UI::BookParent);
        test(ui.currentBranch() == UI::Physical && ui.nextPages.empty(), "Up creates a new history path");
        ui.testDpi = 1.5f;
        ensure(SetWindowPos(gfx.hwnd, nullptr, 0, 0, 1000, 670, SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOZORDER) !=
                   FALSE,
               "Small test client");
        ui.bookArticle(land);
        draw(L"narrow");
        click(UI::BookEntry + east);
        click(UI::BookBack);
        test(ui.pageState.id == land, "Small client click at scaled DPI");
        // Compose every installed article in each language without rasterizing 80,000 frames.
        // Find a real linked phrase which spans lines at the current panel width.
        size_t paragraphs = 0, countLinks = 0, missing = 0, unpaired = 0;
        vector<pair<int, int>> wrapped;
        auto asKey = [&](int i) {
            auto& key = directory.all[i].key;
            string value(key.size() * 4, 0);
            value.resize(WideCharToMultiByte(CP_UTF8, 0, key.data(), int(key.size()), value.data(),
                                             int(value.size()), nullptr, nullptr));
            return value;
        };
        ofstream leads(root / (zh ? L"openings-zh.tsv" : L"openings-en.tsv"));
        leads << "id\tcategory\ttitle\tfirst_paragraph\n";
        auto utfLine = [](Str s) {
            for (auto& c : s)
                if (c == L'\r' || c == L'\n' || c == L'\t')
                    c = L' ';
            int size = WideCharToMultiByte(CP_UTF8, 0, s.data(), int(s.size()), nullptr, 0, nullptr, nullptr);
            string line(size, 0);
            WideCharToMultiByte(CP_UTF8, 0, s.data(), int(s.size()), line.data(), size, nullptr, nullptr);
            return line;
        };
        ofstream audit(root / (zh ? L"targets-zh.tsv" : L"targets-en.tsv"));
        audit << "id\tparagraphs\tlinks\ttargets\tunlinked_relations\n";
        ofstream paragraphsFile(root / (zh ? L"paragraphs-zh.tsv" : L"paragraphs-en.tsv"));
        ofstream spansFile(root / (zh ? L"links-zh.tsv" : L"links-en.tsv"));
        ofstream namesFile(root / (zh ? L"names-zh.tsv" : L"names-en.tsv"));
        paragraphsFile << "id\tparagraph\tprose\tsize\tweight\ttext\n";
        spansFile << "id\tparagraph\tstart_utf16\tlength_utf16\ttarget\tlabel\n";
        namesFile << "id\tcategory\ttitle\tenglish\tlocal\taliases\tindex_names\tattested_forms\n";
        for (int i : ui.alphabet) {
            auto& e = directory.all[i];
            Str indexNames, forms;
            auto join = [](Str& dest, const Str& value) {
                if (!value.empty())
                    dest += (dest.empty() ? L"" : L"|") + value;
            };
            for (auto j : e.indexNames) {
                join(indexNames, directory.indexNames[j][2]);
                join(indexNames, directory.indexNames[j][3]);
            }
            for (auto j : e.testimony) {
                join(forms, directory.names[j][1]);
                join(forms, directory.names[j][2]);
            }
            namesFile << asKey(i) << '\t' << e.category << '\t' << utfLine(ui.entryTitle(i)) << '\t'
                      << utfLine(e.en) << '\t' << utfLine(e.zh) << '\t' << utfLine(e.aliases) << '\t'
                      << utfLine(indexNames) << '\t' << utfLine(forms) << '\n';
            vector<int> clicked;
            auto prior = paragraphs, priorLinks = countLinks;
            ui.inspectParagraph = [&](const Str& s, const vector<UI::BookRun>& spans, int size, int weight,
                                      bool prose) {
                ++paragraphs;
                paragraphsFile << asKey(i) << '\t' << paragraphs - prior << '\t' << prose << '\t' << size
                               << '\t' << weight << '\t' << utfLine(s) << '\n';
                if (paragraphs == prior + 1)
                    leads << asKey(i) << "\t" << directory.all[i].category << "\t" << utfLine(s) << "\t";
                if (paragraphs == prior + 2)
                    leads << utfLine(s) << "\n";
                if (s.find(L"[[") != Str::npos || s.find(L"]]") != Str::npos ||
                    s.find(wchar_t(0xfffd)) != Str::npos) {
                    ++missing;
                    out << "Unresolved markup in " << asKey(i) << endl;
                }
                unsigned end = 0;
                for (auto span : spans) {
                    int id = span.target;
                    ensure(id >= 0 && id < int(directory.all.size()) && id != i && span.start >= end &&
                               span.length && span.start + span.length <= s.size(),
                           "Invalid, self or overlapping link");
                    end = span.start + span.length;
                    spansFile << asKey(i) << '\t' << paragraphs - prior << '\t' << span.start << '\t'
                              << span.length << '\t' << asKey(id) << '\t'
                              << utfLine(s.substr(span.start, span.length)) << '\n';
                    ++countLinks;
                    if (find(clicked.begin(), clicked.end(), id) == clicked.end())
                        clicked.push_back(id);
                    if (!zh || wrapped.size() >= 48 || span.length < 2 ||
                        !Gazetteer::hasHan(s.substr(span.start, span.length)))
                        continue;
                    ComPtr<IDWriteTextLayout> layout;
                    check(gfx.write->CreateTextLayout(s.c_str(), UINT(s.size()), ui.font(size, weight),
                                                      ui.panelW - 44, 100000, &layout));
                    layout->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                    layout->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
                    layout->SetWordWrapping(DWRITE_WORD_WRAPPING_WRAP);
                    UINT32 n = 0;
                    layout->HitTestTextRange(span.start, span.length, 0, 0, nullptr, 0, &n);
                    if (n >= 2)
                        wrapped.emplace_back(i, id);
                }
            };
            ui.pageState.id = i;
            ui.articleTop = 1;
            ui.renderArticle(i);
            ui.inspectParagraph = {};
            ensure(paragraphs > prior, "Empty article");
            audit << asKey(i) << "\t" << paragraphs - prior << "\t" << countLinks - priorLinks << "\t";
            for (int n : clicked)
                audit << asKey(n) << " ";
            audit << "\t";
            for (int n : directory.all[i].related) {
                if (find(clicked.begin(), clicked.end(), n) == clicked.end()) {
                    ++unpaired;
                    audit << asKey(n) << " ";
                }
            }
            audit << "\n";
        }
        out << paragraphs << " paragraphs, " << countLinks << " visible link runs, " << unpaired
            << " unlinked relations, " << missing << " invalid paragraph strings" << endl;
        test(!missing, "No unresolved markup or text replacement characters");
        test(!unpaired, "Related destinations in the article stream");
        if (zh) {
            bool checked = false;
            for (auto [from, to] : wrapped) {
                ui.pageState = {};
                ui.bookArticle(from);
                draw();
                for (float top = 0; top <= ui.bookMax + ui.bookView / 2; top += ui.bookView / 2) {
                    ui.pageState.scroll = min(top, ui.bookMax);
                    draw();
                    vector<pair<int, int>> hits;
                    for (auto& b : ui.buttons)
                        if (b.action == UI::BookEntry + to && b.h >= 10 && b.w > 2)
                            hits.emplace_back(int((b.x + b.w * .5) * ui.scale),
                                              int((b.y + b.h * .5) * ui.scale));
                    for (size_t j = 1; j < hits.size(); j++) {
                        if (hits[j].second - hits[j - 1].second < 7 ||
                            hits[j].second - hits[j - 1].second > 29 || hits[j - 1].first <= hits[j].first)
                            continue;
                        draw(L"wrapped");
                        auto origin = ui.pageState.scroll;
                        for (auto [x, y] : {hits[j - 1], hits[j]}) {
                            ui.down(x, y, false);
                            ui.up(x, y);
                            draw();
                            test(ui.pageState.id == to, "Wrapped link hit reaches the correct object");
                            click(UI::BookBack);
                            test(ui.pageState.id == from && ui.pageState.scroll == origin,
                                 "Return to the same wrapped text");
                        }
                        out << "Wrapped target " << asKey(from) << " -> " << asKey(to) << endl;
                        checked = true;
                        break;
                    }
                    if (checked || top >= ui.bookMax)
                        break;
                }
                if (checked)
                    break;
            }
            test(checked, "Two lines of an actual Chinese link are clickable");
        }
    }
}
