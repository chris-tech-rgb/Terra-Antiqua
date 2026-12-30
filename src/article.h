struct BookRun {
    unsigned start, length;
    int target;
};
float articleTop = 0;
// Cache only vertical advances for this article. A clipped paragraph needs no
// layout, but visible link runs, targets and brushes must use the current frame.
struct ParagraphMetrics {
    int page = -1;
    float width = 0, dpiScale = 0;
    bool zh = false;
    map<tuple<int, int, bool, Str>, float> advances;
} paragraphMetrics;
// Read the exact post-localization paragraph stream in the offline catalogue check.
function<void(const Str&, const vector<BookRun>&, int, int, bool)> inspectParagraph;
Str internal(int id, const Str& label) const {
    return L"[[" + directory.all[id].key + L":" + label + L"]]";
}
// Only authored prose, titles and explicit cross-references accept links.
// Preserve bibliographic text, attested forms, controls and index names literally.
void articleParagraph(const Str& raw, unsigned colour = 0xdce7eb, int size = 14, int weight = 400,
                      bool prose = false) {
    if (raw.empty())
        return;
    auto& cache = paragraphMetrics;
    if (cache.page != pageState.id || cache.width != panelW || cache.dpiScale != scale || cache.zh != chinese)
        cache = {pageState.id, panelW, scale, chinese, {}};
    auto key = make_tuple(size, weight, prose, raw);
    // Link resolution changes targets, never the displayed label. The exact
    // localized source and prose flag therefore determine the measured text.
    // Inspection callbacks still receive every paragraph, including clipped ones.
    if (!inspectParagraph && !checkDisplay && (articleTop > clipBottom || articleTop < clipTop)) {
        auto found = cache.advances.find(key);
        if (found != cache.advances.end() && (articleTop > clipBottom || articleTop + found->second < clipTop)) {
            articleTop += found->second;
            return;
        }
    }
    vector<BookRun> spans;
    Str plain = prose ? Str{} : raw;
    auto links = prose ? directory.links.find(pageState.id) : directory.links.end();
    auto alpha = [](wchar_t c) {
        // GetStringTypeW also recognises non-ASCII names in the C locale.
        // Han text has no word spaces. Use only the phrases curated for this entry.
        if (c >= 0x2fff)
            return false;
        WORD flags = 0;
        return (c >= 0x300 && c <= 0x36f) ||
               (GetStringTypeW(CT_CTYPE1, &c, 1, &flags) && (flags & (C1_ALPHA | C1_DIGIT)));
    };
    for (size_t i = 0; prose && i < raw.size();) {
        if (raw.compare(i, 2, L"[[") == 0) {
            size_t end = raw.find(L"]]", i + 2), sep = raw.find_first_of(L":|", i + 2);
            if (end != Str::npos && sep < end) {
                int id = directory.find(raw.substr(i + 2, sep - i - 2));
                auto label = raw.substr(sep + 1, end - sep - 1);
                if (!label.empty() && id >= 0 && pageState.id >= 0 && id != pageState.id)
                    spans.push_back({unsigned(plain.size()), unsigned(label.size()), id});
                plain += label;
                i = end + 2;
                continue;
            }
        }
        int ref = -1;
        size_t length = 0;
        if (links != directory.links.end()) {
            for (auto& [word, id] : links->second) {
                if (word.size() <= length || raw.compare(i, word.size(), word) != 0)
                    continue;
                auto j = i + word.size();
                if ((i && alpha(word.front()) && alpha(raw[i - 1])) ||
                    (j < raw.size() && alpha(word.back()) && alpha(raw[j])))
                    continue;
                length = word.size();
                ref = id;
            }
        }
        if (length) {
            if (ref >= 0)
                spans.push_back({unsigned(plain.size()), unsigned(length), ref});
            plain.append(raw, i, length);
            i += length;
        } else
            plain += raw[i++];
    }
    if (checkDisplay)
        checkDisplay(plain);
    if (inspectParagraph) {
        inspectParagraph(plain, spans, size, weight, prose);
        return;
    }
    ComPtr<IDWriteTextLayout> layout;
    check(gfx.write->CreateTextLayout(plain.c_str(), UINT(plain.size()), font(size, weight), panelW - 44,
                                      100000, &layout));
    layout->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
    layout->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
    layout->SetWordWrapping(DWRITE_WORD_WRAPPING_WRAP);
    DWRITE_TEXT_METRICS m{};
    layout->GetMetrics(&m);
    float x = bookX() + 21, y = articleTop;
    const float advance = ceilf(m.height) + 9;
    if (cache.advances.size() < 512 && raw.size() <= 8192)
        cache.advances.try_emplace(std::move(key), advance);
    articleTop += advance;
    if (y > clipBottom || articleTop < clipTop)
        return;
    ComPtr<ID2D1SolidColorBrush> accent;
    if (!spans.empty())
        check(gfx.canvas->CreateSolidColorBrush(ColorF(mint), &accent));
    for (auto span : spans) {
        DWRITE_TEXT_RANGE range{span.start, span.length};
        layout->SetDrawingEffect(accent.Get(), range);
        layout->SetUnderline(TRUE, range);
        UINT32 count = 0;
        layout->HitTestTextRange(span.start, span.length, x, y, nullptr, 0, &count);
        if (!count)
            continue;
        vector<DWRITE_HIT_TEST_METRICS> rects(count);
        check(layout->HitTestTextRange(span.start, span.length, x, y, rects.data(), count, &count));
        // DirectWrite returns a separate run on each wrapped line, also
        // for fallback fonts. Never extend a hit into the next line or row.
        for (UINT32 n = 0; n < count; ++n) {
            auto& r = rects[n];
            if (r.width > 0 && r.height > 0)
                hit(r.left, r.top, r.width, r.height, BookEntry + span.target, entryTitle(span.target));
        }
    }
    gfx.canvas->DrawTextLayout(Point2F(x, y), layout.Get(), ink(colour));
}
void articleProse(const Str& text, unsigned colour = 0xdce7eb, int size = 14, int weight = 400) {
    articleParagraph(text, colour, size, weight, true);
}
void bookTag(const Str& s) {
    articleTop += 8;
    articleParagraph(s, gold, 13, 600);
}
void bookSource(const Str& label, const Str& url) {
    if (!url.starts_with(L"https://") && !url.starts_with(L"http://")) {
        articleParagraph(label, muted, 13);
        return;
    }
    auto y = articleTop;
    articleParagraph(L"\u2197  " + (label.empty() ? tr(L"Source") : label), 0xaac9f2, 13, 600);
    if (y < clipBottom && articleTop > clipTop) {
        hit(bookX() + 20, y, panelW - 40, articleTop - y - 6, BookExternal + int(bookActions.size()),
            tr(L"Open external source"));
        bookActions.push_back(url);
    }
}
Str bookDates(const Str& a, const Str& b) {
    if (a.empty() && b.empty())
        return tr(L"Undated");
    if (a.empty() || b.empty())
        return tr(L"Partial date") + L" " + labelYear(stoi(a.empty() ? b : a));
    int l = stoi(a), r = stoi(b);
    if (!l || !r)
        return tr(L"Undated");
    return l == r ? labelYear(l) : labelYear(l) + L" – " + labelYear(r);
}
Str languageName(const Str& text) {
    static const map<Str, Str> names = {
        {L"akk", L"Akkadian"},      {L"cana", L"Canaanite"},
        {L"cop", L"Coptic"},        {L"egy", L"Egyptian"},
        {L"grc", L"Ancient Greek"}, {L"hbo", L"Biblical Hebrew"},
        {L"la", L"Latin"},          {L"peo", L"Old Persian"},
        {L"sa", L"Sanskrit"},       {L"und", L"Language unspecified"},
        {L"xur", L"Urartian"},      {L"zh", L"Chinese"},
    };
    return tr(names.contains(text) ? names.at(text) : Gazetteer::bi(text));
}
void indexBlock(const Gazetteer::Entry& e) {
    auto forms = directory.alternativesFor(e);
    auto primary = directory.indexTitle(e);
    bool named = !e.en.empty() && !e.en.starts_with(L"Unnamed ");
    bool pair = named && primary != Gazetteer::title(e);
    if (pair || !forms.empty())
        bookTag(tr(e.category == 16 ? L"Search terms" : L"Index names and aliases"));
    if (pair)
        articleParagraph(primary, white, 15, 600);
    if (e.referenceName)
        articleParagraph(tr(L"Modern reference name only. The older waters are documented separately."), gold,
                         13);
    Str other;
    for (auto& term : forms) {
        if (chinese && term.find(L" · ") != Str::npos)
            articleParagraph(term, white, 14);
        else {
            if (!other.empty())
                other += L"    /    ";
            other += term;
        }
    }
    if (!other.empty())
        articleParagraph(other, muted, 13);
    if (named && e.category < 10 && e.testimony.empty() && !e.referenceName)
        articleParagraph(tr(L"No dated name is linked to this feature."), muted, 13);
    else if ((pair || !forms.empty()) && e.category < 16 && !e.referenceName)
        articleParagraph(tr(L"Index names identify the feature. They do not date the name."), muted, 13);
}
void nameReferences(const Gazetteer::Entry& e) {
    if (!chinese || e.indexNames.empty())
        return;
    bookTag(tr(L"Chinese name references"));
    vector<Str> cited;
    for (int j : e.indexNames) {
        auto& a = directory.indexNames[j];
        if (find(cited.begin(), cited.end(), a[5]) != cited.end())
            continue;
        cited.push_back(a[5]);
        bookSource(a[4], a[5]);
    }
}
#include "article_opening.h"

// A separate, modern, north-up comparison. Do not paint a managed lake into
// the ancient surface, or silently change the globe's water/road hit masks.
float lakeOffset = 0, lakeHeight = 0;
float routeLinkOffset = 0;
void sharedRoutePoints(const Gazetteer::HellenicGroup& h, int choice) {
    using Dates = Gazetteer::HellenicGroup::Dates;
    routeLinkOffset = articleTop + pageState.scroll - clipTop;
    bookTag(tr(L"Routes sharing a mapped point"));
    articleParagraph(tr(L"A shared point alone does not establish an ancient junction or simultaneous use."), muted, 13);
    for (Dates window : {Dates::Overlap, Dates::Separate, Dates::Incomplete}) {
        bool heading = false;
        for (const auto& [id, contacts] : h.sharedAnchors) {
            const auto& other = directory.hellenicGroups.at(id);
            if (h.compareDates(other) != window || !h.sharesWith(id,choice)) continue;
            if (!heading) {
                bookTag(tr(window == Dates::Overlap ? L"Shared evidence period" :
                           window == Dates::Separate ? L"Different evidence periods" : L"Dating incomplete"));
                heading = true;
            }
            Str via;
            for (int i = 1; i <= int(other.alternatives.size()); ++i)
                if (any_of(contacts.begin(), contacts.end(), [&](auto pair) {
                        return (!choice || pair.first == choice) && pair.second == i;
                    })) via += L" · " + tr(other.alternatives[i-1].via);
            const bool overlap = window == Dates::Overlap;
            int a = overlap ? max(h.first,other.first) : other.first;
            int b = overlap ? min(h.last,other.last) : other.last;
            Str dates = other.modelled() ? tr(L"Modelled road") : a ? labelYear(a) : tr(L"No secure date");
            if (a != b) dates += L" – " + labelYear(b);
            const bool current = overlap && a <= state.year && state.year <= b;
            articleProse(internal(id,entryTitle(id)) + via + L"  ·  " + dates,
                         current ? mint : muted, 13, current ? 600 : 400);
        }
    }
}
void revealLakeFigure() {
    if (lakeOffset < pageState.scroll || lakeOffset + lakeHeight > pageState.scroll + bookView)
        pageState.scroll = clamp(lakeOffset - 6.f, 0.f, bookMax);
}
static int waterInset(const Str& key) {
    if (key == L"road-east-mes-narmalcha" || key == L"feature-habbaniyah") return 0;
    if (key == L"road-east-mes-sippar" || key == L"road-east-mes-arbela-babylon" || key == L"hydro-175140") return 1;
    if (key == L"road-east-ir-fars-joreh" || key == L"hydro-15360") return 2;
    if (key == L"road-east-ca-upper-tigris" || key == L"hydro-14682") return 3;
    if (key == L"road-east-lv-hermus" || key == L"hydro-14677") return 4;
    if (key == L"road-east-lv-ascania" || key == L"hydro-1342") return 5;
    return -1;
}
void lakeFigure(int index, bool showSketch) {
    struct ObservedWater {
        int cols, rows;
        double west, south, east, north;
        const char* const* encoded;
    };
    #include "road_water.inc"
    const auto& [cols,rows,west,south,east,north,encoded] = rasters[index];
    constexpr unsigned ramp[] = {0x525941,0x326e70,0x2088a1,0x38b2cc,0x83e2ee};
    const float w = panelW - 40, x = bookX() + 20;
    lakeOffset = articleTop + pageState.scroll - clipTop;
    articleParagraph(tr(L"Surface water occurrence · 1984–2021"), mint, 13, 600);
    const float y = articleTop;
    const double kmWide = (east - west) * 111.32 * cos((north + south)*.5*Rad);
    const float width = min(w, 326.f), height = width * float((north-south)*110.91/kmWide);
    const float left = x + (w - width)*.5f;
    articleTop += height + 53;
    lakeHeight = articleTop + pageState.scroll - clipTop - lakeOffset;
    if (inspectParagraph || y > clipBottom || articleTop < clipTop) return;
    if (!gfx.lakeOccurrence || gfx.lakeRaster != index) {
        gfx.lakeOccurrence.Reset();
        vector<unsigned> pixels;
        pixels.reserve(cols*rows);
        auto digit = [](char c){return c <= '9' ? c-'0' : c-'A'+10;};
        for (int j = 0; j < rows; ++j) {
            const char* s = encoded[j];
            const auto end = pixels.size()+cols;
            while (*s) {
                const int band = *s-'0', count = digit(s[1])*16+digit(s[2]);
                ensure(band >= 0 && band < 5 && count > 0 && pixels.size()+count <= end, "Lake inset run");
                pixels.insert(pixels.end(),count,0xff000000u | ramp[band]);
                s += 3;
            }
            ensure(pixels.size() == end, "Lake inset row width");
        }
        auto props = D2D1::BitmapProperties(
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
        check(gfx.canvas->CreateBitmap(D2D1::SizeU(cols, rows), pixels.data(), cols*4, props, &gfx.lakeOccurrence));
        gfx.lakeRaster = index;
    }
    box(x,y,w,height,0,base,1);
    auto rect = D2D1::RectF(left, y, left + width, y + height);
    gfx.canvas->DrawBitmap(gfx.lakeOccurrence.Get(),rect);
    if (showSketch) {
        // Project the same study again at inset scale. A gap in the atlas
        // remains a gap here. All strokes are clipped to the satellite tile.
        const auto& h = directory.hellenicGroups.at(pageState.id);
        gfx.canvas->PushAxisAlignedClip(rect,D2D1_ANTIALIAS_MODE_ALIASED);
        for (int k = 0; k < h.count; ++k) {
            const bool emphasis = h.alternatives.empty() || h.highlights(pageState.roadId,h.firstId+k);
            float px = 0, py = 0;
            double phase = 0;
            bool first = true;
            for (auto [lon,lat] : directory.hellenicNetwork.at(h.firstId + k).points) {
                float ax = left + width * float((lon - west)/(east - west));
                float ay = y + height * float((north - lat)/(north - south));
                if (!first) {
                    const float length = hypotf(ax-px,ay-py);
                    for (double d = 0; d < length; ) {
                        const bool draw = phase < 6;
                        const double step = min(length - d, (draw ? 6. : 10.) - phase);
                        if (step <= 0 || d+step <= d) break;
                        if (draw) {
                            float u = float(d/length), v = float((d+step)/length);
                            float sx = lerp(px,ax,u), sy = lerp(py,ay,u);
                            float ex = lerp(px,ax,v), ey = lerp(py,ay,v);
                            if (emphasis) line(sx,sy,ex,ey,base,3.4f);
                            line(sx,sy,ex,ey,emphasis ? 0xffcc71 : 0xd5cec3,emphasis ? 1.8f : 1.f);
                        }
                        phase += step;
                        if (phase >= 10) phase = 0;
                        d += step;
                    }
                }
                px = ax; py = ay; first = false;
            }
        }
        gfx.canvas->PopAxisAlignedClip();
    }
    const int km = kmWide < 18 ? 2 : kmWide < 35 ? 5 : 10;
    const float u = left + 10, v = y + height - 11, d = width * float(km/kmWide);
    box(u-6,v-13,d+59,21,4,base,.89f);
    line(u,v,u+d,v,white,1.4f);
    for (float z : {u,u+d}) line(z,v-5,z,v+1,white,1.3f);
    text(to_wstring(km) + L" km",u+d+5,v-13,46,21,11,white);
    text(L"N",left+width-25,y+13,20,19,11,white,600,true);
    line(left+width-15,y+5,left+width-15,y+17,white,1.3f);
    for (float t : {-4.f,4.f}) line(left+width-15,y+5,left+width-15+t,y+11,white,1.3f);
    constexpr const wchar_t* cuts[] = {L"0%",L"<25%",L"25–49%",L"50–74%",L"75–100%"};
    for (int j=0;j<5;++j) {
        const float cell = w / 5.f, a = x+cell*j;
        box(a,y+height+5,cell-1,5,0,ramp[j],1);
        text(cuts[j],a,y+height+10,cell,17,11,white,400,true);
    }
    text(L"Source: EC JRC/Google",x,y+height+27,144,18,11,muted);
    if (showSketch) {
        float badge = x+w-100;
        for (int j=0;j<3;++j) line(badge+8*j,y+height+36,badge+8*j+5,y+height+36,0xffcc71,1.7f);
        text(tr(L"Inferred"),badge+24,y+height+27,75,18,11,gold,600);
    }
}

// Small remnants get lost at globe scale. Use the route vertices themselves
// for a north-up comparison. Never draw between separately authored strokes.
float branchPlanOffset = 0;
void branchPlan(const Str& key) {
    static constexpr const wchar_t* merkes[] = {
        L"road-east-mes-merkes-temple", L"road-east-mes-merkes-east",
        L"road-east-mes-merkes-upper", L"road-east-mes-merkes-flanks",
        L"road-east-mes-merkes-south", L"road-east-mes-merkes-east-block"};
    static constexpr const wchar_t* gangush[] = {
        L"road-east-ir-gangush-south", L"road-east-ir-gangush-west", L"road-east-ir-gangush-east",
        L"road-east-ir-gangush-northwest", L"road-east-ir-gangush-southwest"};
    static constexpr const wchar_t* babylon[] = {
        L"road-east-mes-babylon-bridge", L"road-east-mes-babylon-procession",
        L"road-east-mes-babylon-crossing", L"road-east-mes-babylon-east",
        L"road-east-mes-merkes-temple", L"road-east-mes-merkes-east"};
    static constexpr const wchar_t* gorgan[] = {
        L"road-east-ir-gorgan-axis", L"road-east-ir-gorgan-hollows", L"road-east-ir-gorgan-lane"};
    static constexpr const wchar_t* dasht[] = {L"road-east-ir-dasht-avenues"};
    static constexpr const wchar_t* camp[] = {L"road-east-ir-kharabeh-causeways"};
    static constexpr const wchar_t* hatra[] = {
        L"road-east-mes-hatra-ashur", L"road-east-mes-hatra-ashur-foietta", L"road-east-mes-hatra-saadya"};
    struct Plan {
        const wchar_t* const* ids;
        size_t count;
        double latitude;
        int metres;
        const wchar_t *title, *note;
    };
    // A neighbourhood takes precedence over the wider plan for its own pages.
    static constexpr Plan plans[] = {
        {merkes, size(merkes), 32.54, 50, L"Merkes · excavated streets",
         L"Gold marks this entry. The street names come from the excavation plan."},
        {gangush, size(gangush), 37.49, 1000, L"Gangush · hollow ways",
         L"Gold marks this entry. Pottery dates the settlements, not the tracks."},
        {camp, size(camp), 37.103, 100, L"Qal‘eh Kharabeh · bank axes",
         L"Paths may have run alongside the canal."},
        {dasht, size(dasht), 37.177, 25, L"Dasht Qal‘eh · possible street axes",
         L"Dashed axes follow the pillar rows. The street widths are unknown."},
        {hatra, size(hatra), 35.59, 10000, L"East of Hatra · two readings",
         L"Gold marks this entry. The two surveys may trace the same road."},
        {gorgan, size(gorgan), 37.456, 200, L"Fort 4 · undated traces",
         L"Gold marks this entry. No track aligns with a gate."},
        {babylon, size(babylon), 32.54, 250, L"Babylon · street plan",
         L"Gold marks this entry. Dashes indicate proposed links."}
    };
    auto inPlan = [](const Plan& p, const Str& name) {
        return find(p.ids,p.ids+p.count,name)!=p.ids+p.count ||
               (p.ids == gangush && name.starts_with(L"road-east-geo-irn-gangush-")) ||
               (p.ids == hatra && name.starts_with(L"road-east-geo-mes-ashur-"));
    };
    auto plan = find_if(begin(plans),end(plans),[&](const Plan& p) {
        return inPlan(p,key);
    });
    if (plan == end(plans)) return;
    branchPlanOffset = articleTop + pageState.scroll - clipTop;
    articleParagraph(tr(plan->title), mint, 13, 600);
    const float x = bookX()+20, y = articleTop, w = panelW-40;
    const float height = min(211.f, w*.71f);
    articleTop += height+6;
    if (!inspectParagraph && y < clipBottom && y+height > clipTop) {
        const double sx = 111320. * cos(plan->latitude*Rad);
        double x0=1e9, x1=-1e9, y0=1e9, y1=-1e9;
        auto visit = [&](auto fn) {
            auto draw = [&](int id) {
                if (id < 0) return;
                const auto& group = directory.hellenicGroups.at(id);
                for (int j=0;j<group.count;++j)
                    fn(id==pageState.id, group.kind==L"Reconstructed corridor", group.modelled(),
                       directory.hellenicNetwork.at(group.firstId+j).points);
            };
            for (size_t i=0;i<plan->count;++i) draw(directory.find(plan->ids[i]));
            if (modelledRoads && directory.modelIndex >= 0 &&
                !(state.material == State::Roads && state.documentedRoadsOnly()))
                for (int id : directory.all[directory.modelIndex].related)
                    if (inPlan(*plan,directory.all[id].key)) draw(id);
        };
        visit([&](bool,bool,bool,const auto& path) {
            for (const auto& [a,b]:path) {
                x0=min(x0,a); x1=max(x1,a); y0=min(y0,b); y1=max(y1,b);
            }
        });
        // At the scale of the survey a short gap can disappear under a single
        // pixel. Centre its own inset on the two ends and clip the context.
        const bool local = key.starts_with(L"road-east-geo-irn-gangush-");
        if (local) {
            const auto& b = directory.hellenicGroups.at(pageState.id).bounds;
            const double half = max(350., max((b.e-b.w)*sx, (b.n-b.s)*110900.) * 1.5);
            x0 = (b.w+b.e)*.5 - half/sx;
            x1 = (b.w+b.e)*.5 + half/sx;
            y0 = (b.n+b.s)*.5 - half/110900.;
            y1 = (b.n+b.s)*.5 + half/110900.;
        }
        const double px=min((w-38.)/max(1.,(x1-x0)*sx),(height-39.)/max(1.,(y1-y0)*110900.));
        box(x,y,w,height,8,0x091722,1);
        if (local)
            gfx.canvas->PushAxisAlignedClip(RectF(x+6,y+6,x+w-28,y+height-26),D2D1_ANTIALIAS_MODE_ALIASED);
        for (bool top : {false,true}) visit([&](bool active,bool inferred,bool model,const auto& path) {
            if (active!=top) return;
            float u=0,v=0,spacing=0;
            bool first=true;
            for (const auto& [a,b]:path) {
                float r=x+w*.5f+float((a-(x0+x1)*.5)*sx*px);
                float s=y+(height-19)*.5f-float((b-(y0+y1)*.5)*110900.*px);
                if (!first) {
                    float len=hypotf(r-u,s-v);
                    if (model && len > 0) {
                        while (spacing < len) {
                            dot(lerp(u,r,spacing/len),lerp(v,s,spacing/len),active ? 1.6f : 1.f,active ? gold : ModelColour);
                            spacing += 4.f;
                        }
                        spacing -= len;
                    }
                    const int n=model ? 0 : inferred ? max(2,int(round(len/6))) : 1;
                    for (int k=0;k<n;++k) {
                        const float lo=float(k)/n, hi=(k+1==n ? 1.f : (k+.61f)/n);
                        line(lerp(u,r,lo),lerp(v,s,lo),lerp(u,r,hi),lerp(v,s,hi),
                             active ? gold : 0x80bcbf,active ? 2.8f : 1.65f);
                    }
                }
                u=r; v=s; first=false;
            }
        });
        if (local) gfx.canvas->PopAxisAlignedClip();
        const int metres = local ? 100 : plan->metres;
        const float left=x+12, right=left+float(metres*px), bottom=y+height-12;
        line(left,bottom,right,bottom,white,1.3f);
        for (float q : {left,right}) line(q,bottom,q,bottom-5,white,1.3f);
        text(metres >= 1000 ? to_wstring(metres/1000)+L" km" : to_wstring(metres)+L" m",right+6,bottom-11,54,18,11,white);
        text(L"N",x+w-25,y+14,20,18,11,white,600,true);
        line(x+w-15,y+6,x+w-15,y+17,white,1.3f);
        for (float t : {-4.f,4.f}) line(x+w-15,y+6,x+w-15+t,y+11,white,1.3f);
    }
    articleParagraph(tr(plan->note), muted,12);
}

// North-up detail uses the same block rings as the globe. Local equirectangular
// metres on WGS84 at the site latitude, shown only over this small excavation.
void planDetail(float x, float y, float w) {
    if (inspectParagraph || y > clipBottom || y + 224 < clipTop)
        return;
    double west = 1.e9, east = -1.e9, south = 1.e9, north = -1.e9;
    auto metres = [](double lon, double lat) {
        return pair{(lon - 14.4848) * 84440., (lat - 40.7493) * 111049.};
    };
    for (auto& b : directory.blocks)
        for (auto [lon, lat] : b.ring) {
            auto [u, v] = metres(lon, lat);
            west = min(west, u);
            east = max(east, u);
            south = min(south, v);
            north = max(north, v);
        }
    double scaleMetres = min((w - 22.) / max(1., east - west), 173. / max(1., north - south));
    box(x, y, w, 218, 9, 0x091722, 1);
    for (auto& b : directory.blocks) {
        float pu = 0, pv = 0;
        bool prior = false;
        for (auto [lon, lat] : b.ring) {
            auto [u, v] = metres(lon, lat);
            float px = x + w * .5f + float((u - (west + east) * .5) * scaleMetres);
            float py = y + 95.f - float((v - (south + north) * .5) * scaleMetres);
            if (prior)
                line(pu, pv, px, py, 0xffd89a, 1.2f);
            pu = px;
            pv = py;
            prior = true;
        }
    }
    float end = x + 14 + float(200 * scaleMetres);
    line(x + 14, y + 202, end, y + 202, mint, 1.6f);
    for (float u : {x + 14, end})
        line(u, y + 198, u, y + 205, mint, 1.5f);
    text(L"200 m", end + 7, y + 190, 60, 23, 12, mint);
    text(tr(L"North up") + L"   ·   " + labelYear(79), x + w - 168, y + 190, 155, 23, 12, white, 400, true);
}
#include "road_study_ui.h"
#include "person_article.h"
#include "delta_chart.h"
#include "sarno_chart.h"
void renderArticle(int row) {
    auto& e = directory.all[row];
    if (e.category == 10 || e.category == 11 || e.category == 14 || e.category == 16)
        articleProse(entryTitle(row), white, 22, 600);
    else
        articleParagraph(entryTitle(row), white, 22, 600);
    if (personArticle(row))
        return;
    // Preserve the first paragraph ahead of metadata and tools. A source
    // caption, marker location or date picker is never the article opening.
    const auto authored = directory.readings.find(row);
    bool movedText = false;
    if (authored != directory.readings.end())
        articleProse(tr(authored->second.prose));
    else if (e.category == 14) {
        const auto& a = directory.changes.at(e.sourceRow);
        articleProse(chinese ? a[12] : a[11]);
        movedText = true;
    } else if (e.category == 10) {
        const auto& r = records.at(byId.at(e.source));
        Str intro;
        if (e.key.starts_with(L"site-hydro"))
            intro = tr(L"The samples record changes in local moisture conditions.");
        else if (e.key.starts_with(L"site-lakes"))
            intro = tr(L"Lake levels are compared with the range of levels recorded in this basin.");
        else if (e.key.starts_with(L"site-paired"))
            intro = tr(L"Two estimates of relative water level are available for this lake basin.");
        else if (e.key.starts_with(L"site-sea"))
            intro = tr(L"Coastal samples record past sea levels relative to the local land.");
        else if (e.key.starts_with(L"site-coral-"))
            intro = tr(L"The height of coral growth helps constrain past sea levels here.");
        if (intro.empty()) {
            articleProse(r.text);
            movedText = true;
        } else
            articleParagraph(intro);
    } else if (e.category == 11) {
        const auto& r = readings.at(e.sourceRow);
        articleProse(chinese ? r.local : r.note);
        movedText = true;
    } else if (auto polar = directory.polarNotes.find(e.key); polar != directory.polarNotes.end()) {
        articleProse(chinese ? polar->second.second : polar->second.first);
        movedText = true;
    } else if (e.category == 15) {
        const auto& a = directory.ports.at(e.sourceRow);
        articleProse(chinese ? a[13] : a[12]);
        movedText = true;
    } else
        articleProse(geographicOpening(row));
    auto references = [&] {
        if (authored != directory.readings.end())
            for (auto& [title, url] : authored->second.references)
                bookSource(tr(title), url);
    };
    const bool researchFeature = e.category < 10 && row >= directory.physical && !e.routed;
    auto relatedEntries = [&] {
        if (!e.related.empty()) {
            bookTag(tr(L"Related entries"));
            for (int n : e.related) {
                auto contact = directory.contacts.find({min(row, n), max(row, n)});
                Str kind = contact == directory.contacts.end() ? facetName(facets[n])
                           : contact->second == L"headwaters"  ? tr(L"Headwaters")
                           : contact->second == L"junction"    ? tr(L"Reference channel junction")
                                                               : tr(L"Reference lake contact");
                articleProse(internal(n, entryTitle(n)) + L"  ·  " + kind, muted, 13);
                // Some research anchors carry only a short source identifier.
                // Keep each citation attached to its specific linked study.
                const auto& related = directory.all[n];
                if (researchFeature && e.works.empty() && related.category == 14) {
                    const auto& study = directory.changes[related.sourceRow];
                    bookSource(study[13], study[14]);
                }
            }
        }
    };
    if (e.directoryOnly()) {
        deltaArticle(e, row);
        sarnoArticle(e, row);
        if (e.subject == Gazetteer::ReferenceType::Rivers && directory.riverContext.contains(row)) {
            if (articleTop + 32 > clipTop && articleTop < clipBottom)
                button(BookLocate, bookX() + 20, articleTop, panelW - 40, 30,
                       tr(L"Compare river course"), true, 13, 600);
            articleTop += 37;
            if (!gfx.drainageVisible()) articleParagraph(tr(L"River lines are hidden"), gold, 13);
        }
        if (e.hasLocator()) {
            articleParagraph(coordinate(e.x, e.y), muted, 13);
            if (articleTop + 32 > clipTop && articleTop < clipBottom)
                button(BookLocate, bookX() + 20, articleTop, panelW - 40, 30, tr(L"Locate"), false, 13, 600, {}, true);
            articleTop += 37;
            if (int index = waterInset(e.key); index >= 0) lakeFigure(index,false);
        } else
            personLocality(row);
        placePassages(row);
        auto roadDates = [&](int first, int last) {
            articleParagraph(tr(L"Source date limits") + L"   " +
                                 (first ? labelYear(first) : tr(L"Unknown")) + L" – " +
                                 (last ? labelYear(last) : tr(L"Unknown")),
                             gold, 13);
            // Freeze the year at selection so playback cannot rewrite a page being read.
            if (pageState.roadPickYear)
                articleParagraph(tr(L"Selected at") + L" " + labelYear(pageState.roadPickYear) + L"  ·  " +
                                     tr(roadStatus(first, last, pageState.roadPickYear)),
                                 muted, 13);
        };
        if ((row == directory.appia || row == directory.desertRoad) && pageState.roadId >= 0) {
            for (const auto& r : directory.roadParts)
                if (r.article == row && r.fid == pageState.roadId) {
                    bookTag(tr(L"Road segment"));
                    articleParagraph(tr(themes()[State::Roads].labels[r.style]), mint, 13);
                    roadDates(r.start, r.end);
                    break;
                }
        }
        if (row == directory.networkIndex || directory.roadStudies.contains(row)) {
            if (directory.network.empty())
                articleParagraph(tr(L"Regional road network unavailable."), muted, 13);
            auto part = directory.network.find(pageState.roadId);
            if (part != directory.network.end()) {
                auto& r = part->second;
                bookTag(tr(L"Road segment"));
                if (Gazetteer::roadHeading(r.name) && r.name != e.en)
                    articleParagraph(r.name, white, 14, 600);
                articleParagraph(tr(themes()[State::Roads].labels[r.grade]) + L"   ·   " +
                                     tr(r.mainRoad ? L"Main road" : L"Secondary road"),
                                 mint, 13);
                roadDates(r.first, r.last);
                articleParagraph(Gazetteer::roadCredit(r.credit), muted, 13);
            }
        }
        if (row == directory.networkIndex && !directory.roadStudies.empty()) {
            for (int facet : {int(Gazetteer::Road), int(NamedRoads), int(SingleRoadNames), int(ReferenceRoadNames), int(Gazetteer::Voyage)})
                if (facetTotals[facet])
                    roadBrowseButton(facet);
        } else if (auto it = directory.hellenicGroups.find(row); it != directory.hellenicGroups.end()) {
            const auto& h = it->second;
            const bool overview = h.kind.empty();
            const bool model = h.modelled() || row == directory.modelIndex;
            const bool undated = !overview && !h.first;
            if (undated)
                articleParagraph(tr(h.kind) + L" · " + tr(L"No secure date"), gold, 14, 600);
            if (h.first) {
                Str interval = labelYear(h.first);
                if (h.first != h.last) interval += L" – " + labelYear(h.last);
                const Str label = (h.isItinerary() || h.sourceItinerary >= 0) ? tr(L"Text dated to about") : tr(h.kind);
                articleParagraph(label + L" · " + interval, gold, 14, 600);
                int year = state.year;
                articleParagraph(labelYear(year) + L" · " + tr(year >= h.first && year <= h.last ?
                    L"Within the source period" : L"Outside the source period"), mint, 13);
            }
            if (h.isItinerary())
                articleParagraph(tr(L"Mapped sections") + L" · " + to_wstring(h.passages.size()), muted, 13);
            else if (h.alternatives.empty())
                articleParagraph(tr(L"Mapped segments") + L" · " + to_wstring(h.count), muted, 13);
            else
                articleParagraph(e.key == L"road-east-mes-nineveh-halahhi" ? tr(L"Two proposed gate locations") :
                                 e.key == L"road-east-ir-kur" || e.key == L"road-east-ca-upper-tigris" ? tr(L"Two approaches · limits of the evidence") :
                                 tr(L"One journey · alternative routes") + L" · " + to_wstring(h.alternatives.size()), gold, 13, 600);
            if (articleTop + 34 > clipTop && articleTop < clipBottom) {
                float width = panelW - 40, half = (width - 6) * .5f;
                button(BookTravel, bookX() + 20, articleTop, h.first || model ? half : width, 33,
                    model ? tr(L"View model") : overview ? tr(L"View all periods") : undated ? tr(L"Show as reference") :
                    tr(L"View") + L" · " + labelYear(h.first), true, 12, 600);
                if (h.first || model)
                    button(BookTravelLater, bookX() + 26 + half, articleTop, half, 33,
                           tr(model ? L"With approaches" : L"Keep map year"), false, 12, 600);
            }
            articleTop += 41;
            if (!h.detailLabel.empty()) {
                if (articleTop + 30 > clipTop && articleTop < clipBottom)
                    button(BookRouteDetail, bookX() + 20, articleTop, panelW - 40, 30,
                           tr(h.detailLabel), false, 13, 600);
                articleTop += 37;
            }
            if (!h.alternatives.empty()) {
                const int active = h.choiceFor(pageState.roadId);
                const int cols = panelW < 308 ? 2 : 3;
                const float cell = (panelW - 40 + 5) / cols;
                for (int option = 0; option <= int(h.alternatives.size()); ++option) {
                    if (articleTop + 30 > clipTop && articleTop < clipBottom) {
                        const Str label = option ? tr(h.alternatives[option - 1].via) : tr(L"Compare all");
                        button(BookRouteChoice + option, bookX() + 20 + (option % cols) * cell,
                               articleTop, cell - 5, 30, label, active == option, 12, 600);
                    }
                    if ((option + 1) % cols == 0 || option == int(h.alternatives.size())) articleTop += 35;
                }
                articleTop += 3;
            }
            const int choice = h.choiceFor(pageState.roadId);
            int neighbours = 0;
            if (h.eastern && !overview && !h.isItinerary()) {
                for (const auto& contact : h.sharedAnchors)
                    if (h.sharesWith(contact.first,choice)) ++neighbours;
                if (neighbours) {
                    if (articleTop + 30 > clipTop && articleTop < clipBottom)
                        button(BookRouteLinks, bookX() + 20, articleTop, panelW - 40, 30,
                               tr(L"Routes sharing a mapped point") + L" · " + to_wstring(neighbours), false, 13, 600);
                    articleTop += 37;
                } else
                    articleParagraph(tr(L"No shared point with another mapped Eastern route."), muted, 13);
            }
            if (directory.riverContext.contains(row))
                articleParagraph(tr(gfx.drainageVisible() ? L"Modern channel · 1984–2021" :
                                    L"River lines are hidden"), contextBlue, 13, 600);
            if (int index = waterInset(e.key); index >= 0) {
                lakeFigure(index,true);
                if (articleTop + 30 > clipTop && articleTop < clipBottom)
                    button(BookTravelLater, bookX() + 20, articleTop, panelW - 40, 30,
                           tr(L"Show full route at current year"), false, 13, 600);
                articleTop += 37;
            }
            if (h.eastern) branchPlan(e.key);
            if (!h.comparisonNote.empty()) articleParagraph(tr(h.comparisonNote), muted, 13);
            const bool inText = h.isItinerary() || h.sourceItinerary >= 0;
            auto passage = [&](int id) {
                const auto& section = directory.hellenicGroups.at(id);
                return L"§" + section.sourceSection + L"    " + internal(id,entryTitle(id));
            };
            if (h.sourceItinerary >= 0) {
                articleProse(tr(h.kind) + L"  ·  " + internal(h.sourceItinerary, entryTitle(h.sourceItinerary)) +
                             L"  ·  §" + h.sourceSection, mint, 14, 600);
            }
            if (model && e.key.starts_with(L"road-east-geo-span-"))
                articleParagraph(tr(L"Pink dots show possible approaches near uncertain crossings or shores."), SpanColour, 13);
            else if (model)
                articleParagraph(tr(L"Blue dots show possible links without dates."), ModelColour, 13);
            else if (inText)
                articleParagraph(tr(L"The dating is approximate. It describes the text, not the years of traffic. Dashed lines are possible approaches."), muted, 13);
            else
                articleParagraph(tr(h.eastern ? L"Dates describe the evidence. Dashes show possible routes. Pale lines are undated or outside the source period." :
                                    L"Dates refer to the evidence. Dashed corridors are inferred. Pale lines fall outside the source period."), muted, 13);
            if (h.isItinerary()) {
                bookTag(tr(L"In the order of the text"));
                for (int id : h.passages) articleProse(passage(id), muted, 13);
                articleProse(internal(h.parent, entryTitle(h.parent)), mint, 13);
            } else if (h.eastern && overview) {
                if (row == directory.easternIndex) {
                    bookTag(tr(L"By written source"));
                    for (int id : e.related) {
                        auto item = directory.hellenicGroups.find(id);
                        if (item != directory.hellenicGroups.end() && item->second.isItinerary())
                            articleProse(internal(id,entryTitle(id)) + L"  ·  " +
                                         to_wstring(item->second.passages.size()) + L" " + tr(L"segments"), muted, 13);
                    }
                }
                bookTag(tr(row == directory.easternIndex ? L"Browse by region" : L"Routes and source dates"));
                for (int id : e.related) {
                    auto item = directory.hellenicGroups.find(id);
                    if (item == directory.hellenicGroups.end() || item->second.isItinerary()) continue;
                    const auto& sub = item->second;
                    if (row == directory.modelIndex ? !sub.modelled() : sub.parent != row) continue;
                    Str dates = sub.modelled() ? tr(L"Modelled road") : sub.first ? labelYear(sub.first) : sub.kind.empty() ?
                        to_wstring(sub.count) + L" " + tr(L"segments") : tr(L"No secure date");
                    if (sub.first != sub.last) dates += L" – " + labelYear(sub.last);
                    articleProse(internal(id,entryTitle(id)) + L"  ·  " + dates, muted,13);
                }
            } else if (overview) bookTag(tr(L"Hellenistic routes"));
            else if (h.eastern && h.parent >= 0) {
                articleProse(internal(h.parent, entryTitle(h.parent)), mint, 13);
                if (model && directory.modelIndex >= 0)
                    articleProse(internal(directory.modelIndex, entryTitle(directory.modelIndex)), mint, 13);
            }
            if (neighbours) sharedRoutePoints(h, choice);
        } else if (directory.seaRecords.contains(row))
            seaArticle(row);
        else if (directory.roadStudies.contains(row))
            roadArticle(row);
        else if (e.category == Gazetteer::Voyage ||
            (e.category == Gazetteer::Road && row != directory.networkIndex && !directory.roadParts.empty())) {
            bool ship = e.category == Gazetteer::Voyage;
            if (ship)
                voyageButtons(row, tr(L"View voyage · c. 57 CE"));
            else {
                if (articleTop + 34 > clipTop && articleTop < clipBottom) {
                    button(BookTravel, bookX() + 20, articleTop, 154, 33,
                           tr(L"View") + L" · " + labelYear(-100), true, 13, 600);
                    button(BookTravelLater, bookX() + 182, articleTop, panelW - 202, 33,
                           tr(L"View") + L" · " + labelYear(row == directory.appia ? 334 : 150), false, 13, 600);
                }
                articleTop += 43;
            }
            if (e.category == Gazetteer::Road)
                articleParagraph(
                    tr(row == directory.appia
                           ? L"Viewing includes cross-period lines. Faint stretches do not establish use in that year."
                           : L"Compare the source lines at the same scale. Both buttons show all location "
                             L"classes."),
                    muted, 13);
            if (ship) {
                int n = 0;
                for (auto& call : Gazetteer::calls) {
                    int dest = directory.find(call.ref);
                    if (dest >= 0)
                        articleProse(to_wstring(++n) + L"    " + internal(dest, tr(call.name)), mint, 14);
                }
            }
        }
        if (e.category == Gazetteer::WorldRegion)
            articleParagraph(tr(L"These modern regions are reading guides. Their examples can overlap and "
                                L"imply no ancient division or fixed border."),
                             muted, 13);
        references();
        indexBlock(e);
        for (int n : e.related) {
            if (auto r = directory.hellenicGroups.find(row); r != directory.hellenicGroups.end() && r->second.eastern) {
                if (r->second.sharedAnchors.contains(n)) continue;
                auto other = directory.hellenicGroups.find(n);
                if (other != directory.hellenicGroups.end() &&
                    (other->second.parent == row || (!r->second.kind.empty() && r->second.parent == n) ||
                     other->second.sourceItinerary == row || r->second.sourceItinerary == n)) continue;
            }
            if (auto study = directory.roadStudies.find(row); study != directory.roadStudies.end() &&
                study->second.linksStation(directory.all[n].key))
                continue;
            auto page = directory.readings.find(row);
            if (page != directory.readings.end() &&
                page->second.prose.find(L"[[" + directory.all[n].key + L":") != Str::npos)
                continue;
            articleProse(internal(n, entryTitle(n)) + L"  ·  " + facetName(facets[n]), muted, 13);
        }
        if (e.category == Gazetteer::WorldRegion) {
            if (e.key != L"world-north-america")
                bookSource(tr(L"National Geographic / Continents and islands"),
                           L"https://education.nationalgeographic.org/resource/Continent/?hl=en_US");
            bookSource(tr(L"World regions and names, p. 2"),
                       L"https://www.tup.tsinghua.edu.cn/upload/books/yz/069538-01.pdf#page=2");
        }
        if (e.category == 30)
            bookSource(tr(L"Mainland names and island distinction"),
                       L"https://www.tup.tsinghua.edu.cn/upload/books/yz/069538-01.pdf#page=2");
        if (e.key == L"reading-eurasia" && chinese)
            bookSource(tr(L"Chinese name references"),
                       L"https://www.fj.gov.cn/zwgk/ztzl/sxzygwzxsgzx/flsxkmh/202408/t20240809_6499769.htm");
        return;
    }
    // Only mapped entries have a locator. Keep this separate from authored measurements,
    // sample codes and source coordinates, including conflicting reported locations.
    Str metadata = coordinate(e.x, e.y);
    if (e.key.starts_with(L"site-sarno-") || e.category == 12) metadata = L"≈ " + metadata;
    if (e.key.starts_with(L"change-work-"))
        metadata += L"  ·  " + tr(L"Regional reference point");
    const Str area = e.category == 10 ? records.at(byId.at(e.source)).region : Str{};
    if (e.key.starts_with(L"site-sarno-") && directory.find(sarnoStudy) >= 0)
        metadata += L"  ·  " + internal(directory.find(sarnoStudy), area);
    else if (!area.empty() || !e.region.empty())
        metadata += L"  ·  " + openingRegion(e.region.empty() ? area : e.region, area);
    articleProse(metadata, muted, 12);
    float x = bookX() + 20;
    if (articleTop + 34 > clipTop && articleTop < clipBottom) {
        bool core = e.key.starts_with(L"site-tiber-") || e.key.starts_with(L"site-sarno-");
        button(BookLocate, x, articleTop, 138, 32, tr(core ? L"Evidence map" : L"Locate"), true, 14, 600);
        if (e.category == Gazetteer::Settlement) {
            const auto& site = directory.settlements.at(e.sourceRow);
            const bool here = site.at(state.year) != nullptr;
            button(BookPhase, x + 146, articleTop, panelW - 186, 32,
                   tr(here ? L"View" : L"View phase") + L" · " +
                   labelYear(here ? state.year : site.preferred(state.year).sample), true, 13, 600);
        } else
            button(BookProfile, x + 146, articleTop, panelW - 186, 32, tr(L"Map profile"), false, 13, 600, {},
                   true);
    }
    articleTop += 43;
    if (int index = waterInset(e.key); index >= 0) lakeFigure(index,false);
    if (auto it = directory.waterworkSites.find(row); it != directory.waterworkSites.end()) {
        const auto& window = it->second;
        const auto* currentPhase = window.active(state.year);
        articleParagraph(tr(L"Evidence dates · select to view"), mint, 13, 600);
        for (int k = 0; k < int(window.phases.size()); ++k) {
            const auto& phase = window.phases[k];
            Str period = labelYear(phase.first);
            if (phase.first != phase.last) period += L" – " + labelYear(phase.last);
            Str meaning = tr(phase.label), caption = period + L" · " + meaning;
            if (cueWidth(caption, 12) > panelW - 64) {
                articleParagraph(meaning, currentPhase == &phase ? gold : muted, 13);
                caption = tr(L"View") + L" · " + period;
            }
            if (articleTop + 31 > clipTop && articleTop < clipBottom)
                button(BookWaterwork + k, x, articleTop, panelW - 40, 31, caption,
                       currentPhase == &phase, 12, 600, meaning);
            articleTop += 36;
        }
        articleParagraph(tr(!window.visible(state.year) ? L"Before the display period. Use the date button to see the site." :
                            !currentPhase ? L"Site only · use in this year is uncertain" :
                            L"The symbol locates the site. It does not establish yearly operation."), muted, 13);
        if (window.phases.back().last == 500)
            articleParagraph(tr(L"500 CE marks the map limit. The date gives no evidence of closure."), muted, 13);
        if (auto note = directory.workNotes.find(row); note != directory.workNotes.end()) {
            articleProse(tr(note->second), muted, 13);
            deltaArticle(e, row);
        }
    }
    if (e.key.starts_with(L"site-sarno-") && directory.find(sarnoStudy) >= 0) {
        if (articleTop + 31 > clipTop && articleTop < clipBottom)
            button(BookEntry + directory.find(sarnoStudy), x, articleTop, panelW - 42, 30,
                   tr(L"Compare five buried soils"), false, 13, 600);
        articleTop += 36;
    }
    if (e.key.starts_with(L"site-tiber-") && directory.find(deltaStudy) >= 0) {
        if (articleTop + 31 > clipTop && articleTop < clipBottom)
            button(BookEntry + directory.find(deltaStudy), x, articleTop, panelW - 42, 30,
                   tr(L"Compare all four cores"), false, 13, 600);
        articleTop += 36;
    }
    if (traceable(row)) {
        if (articleTop + 32 > clipTop && articleTop < clipBottom)
            button(TraceRow, x, articleTop, panelW - 42, 32, tr(L"Water connections"), false, 13, 600, {},
                   true);
        articleTop += 41;
    }
    // A passage may also refer to a port, island, or strait.
    placePassages(row);
    if (e.category == Gazetteer::Settlement) {
        const auto& site = directory.settlements.at(e.sourceRow);
        auto viewSite = [&](int action, Str label, bool active = false) {
            if (articleTop + 32 > clipTop && articleTop < clipBottom)
                button(action, x, articleTop, panelW - 40, 32, label, active, 13, 600);
            articleTop += 40;
        };
        viewSite(BookProfile, tr(L"Map profile"));
        if (e.key == L"settlement-pompeii" && !directory.blocks.empty()) {
            viewSite(BookPlan, tr(sitePlanActive() ? L"Hide plan" : L"Show plan · 79 CE"), sitePlanActive());
            if (int plain = directory.find(sarnoStudy); plain >= 0)
                viewSite(BookEntry + plain, tr(L"Sarno plain · buried soils"));
            planDetail(x, articleTop, panelW - 40);
            articleTop += 227;
            articleParagraph(tr(L"Before burial. P-LOD block outlines only. Gaps need not be streets."), muted,
                             13);
        }
        if (site.imported) {
            bookTag(L"Pleiades");
            articleParagraph(tr(L"Position precision") + L"   " + site.accuracy + L" m", muted, 13);
            if (site.neighbour)
                articleParagraph(tr(L"Nearby records within 100 m may overlap. See related entries. The points "
                                    L"do not establish separate settlements."),
                                 gold, 13);
            for (auto [first, last] : site.periods)
                articleParagraph(tr(L"Source period") + L"   " + labelYear(first) + L" – " + labelYear(last),
                                 muted, 13);
        }
        bookTag(tr(site.imported ? L"On the globe" : L"Occupation and names"));
        const auto* current = site.at(state.year);
        int action = BookPhase + 1;
        for (const auto& phase : site.phases) {
            articleParagraph(tr(phase.period) + L"   ·   " + tr(Gazetteer::settlementKind(phase.type)), gold,
                             13, 600);
            articleParagraph(tr(L"Display window") + L"   " + labelYear(phase.start) + L" – " +
                                 labelYear(phase.end),
                             muted, 13);
            if (!phase.name.empty())
                articleParagraph(tr(phase.name), mint, 14, 600);
            else
                articleParagraph(
                    tr(site.imported ? L"Period name not mapped" : L"Ancient name not established"), muted, 13);
            if (phase.area > 0)
                articleParagraph(tr(L"Surveyed site extent") + L"   ~" + decimal(phase.area, 0) + L" ha", mint,
                                 13);
            if (phase.seasonal)
                articleParagraph(tr(L"Seasonal occupation"), muted, 13);
            if (!phase.role.empty())
                articleParagraph(tr(phase.role), muted, 13);
            if (!phase.note.empty())
                articleProse(tr(phase.note));
            if (site.phases.size() > 1)
                viewSite(action, tr(L"View phase") + L" · " + labelYear(phase.sample), current == &phase);
            ++action;
        }
        articleParagraph(tr(L"Dates are evidence windows. A gap need not mean abandonment. Modern index names "
                            L"do not date a settlement."),
                         muted, 13);
        references();
        indexBlock(e);
        relatedEntries();
        return;
    }
    references();
    if (e.category >= 17 && e.category <= 29) {
        auto& obj = directory.offshore.at(e.sourceRow);
        bookTag(chinese ? tr(Gazetteer::oceanTerm(obj.type)) : obj.type);
        indexBlock(e);
        if (e.category < 28) {
            double south = 90, north = -90;
            for (auto& path : obj.paths)
                if (path.kind == L"line" || path.kind == L"area") {
                    south = min(south, path.south);
                    north = max(north, path.north);
                }
            if (north - south >= .02) {
                auto lat = [](double y) { return decimal(abs(y), 2) + (y < 0 ? L"°S" : L"°N"); };
                articleParagraph(tr(L"Reference latitudes") + L"   " + lat(south) + L" – " + lat(north), mint,
                                 13);
            }
            articleParagraph(tr(south > north
                                    ? L"Catalogue position only. No extent or deepest point is implied."
                                    : L"Source coordinates support selection. The name anchor does not "
                                      L"establish an exact depth or ancient limit."));
            articleParagraph(tr(L"Modern reference name. Ocean depth shows the reference bed. Draw a terrain "
                                L"section across the feature for elevations."));
            bookSource(tr(L"Undersea feature terminology"),
                       L"https://iho.int/uploads/user/pubs/bathy/B-6_e4.2.0_2019-ENG-CHN.pdf");
        } else {
            articleParagraph(tr(L"The structural reference stays fixed throughout the timeline. It cannot date "
                                L"a rupture or give a local slip rate."));
        }
        bookSource(e.source, obj.url);
        nameReferences(e);
        relatedEntries();
        return;
    }
    if (auto record = directory.polarNotes.find(e.key); record != directory.polarNotes.end()) {
        bookTag(tr(L"Ice record"));
        if (!movedText)
            articleProse(chinese ? record->second.second : record->second.first);
        bookSource(tr(L"Source"), e.source);
    }
    if (e.key == L"river-111" && e.en == L"Ural") {
        auto target = directory.find(L"region-714");
        if (target >= 0 && directory.all[target].en == L"Ural Mountains" &&
            directory.contacts.contains({min(row, target), max(row, target)}) &&
            directory.contacts.at({min(row, target), max(row, target)}) == L"headwaters") {
            bookSource(L"UNECE  /  Ch. 9",
                       L"https://unece.org/DAM/env/epr/epr_studies/kazakhstan%20II.pdf#page=165");
        }
    }
    if (e.category == 15) {
        auto& a = directory.ports[e.sourceRow];
        bookTag(Gazetteer::precision(e.source));
        articleParagraph(chinese ? a[11] : a[10], mint, 14, 600);
        if (articleTop + 36 > clipTop && articleTop < clipBottom)
            button(BookHarbour, x, articleTop, panelW - 42, 34,
                   tr(L"Show in period") + L"   ·   " + bookDates(a[3], a[4]), true, 13, 600);
        articleTop += 43;
        articleParagraph(
            tr(L"Display window only. It does not establish uninterrupted use or an opening date."), muted, 13);
        if (!movedText)
            articleProse(chinese ? a[13] : a[12]);
        bookSource(a[15], a[16]);
        indexBlock(e);
        for (int n : e.testimony) {
            auto& form = directory.names[n];
            articleParagraph(bookDates(form[5], form[6]) + L"   ·   " + languageName(form[3]), mint, 13);
            Str name = directory.paired(e, form[1]);
            if (!form[2].empty() && form[2] != form[1])
                name += (name.empty() ? L"" : L"   ") + directory.paired(e, form[2]);
            articleParagraph(name, white, 15, 600);
            articleProse(Gazetteer::bi(form[4]) + L"   ·   " + Gazetteer::bi(form[10]), muted, 13);
            bookSource(form[8], form[9]);
        }
    } else if (e.category == 14) {
        auto& a = directory.changes[e.sourceRow];
        bookTag(chinese ? a[10] : a[9]);
        if (!movedText)
            articleProse(chinese ? a[12] : a[11]);
        if (!a[5].empty()) {
            bookTag(tr(L"View on globe"));
            int x0 = 0;
            for (int j : {5, 6}) {
                if (a[j].empty())
                    continue;
                if (articleTop + 36 > clipTop && articleTop < clipBottom)
                    button(j == 5 ? BookEarlier : BookLater, x + x0, articleTop, 152, 34, labelYear(stoi(a[j])),
                           true, 13, 600);
                x0 += 160;
            }
            articleTop += 44;
            articleParagraph(tr(L"Choose a date to pause playback and compare the same view. Dates select "
                                L"scenarios, not event years."),
                             muted, 13);
        } else
            articleParagraph(tr(L"Evidence record only. No dated geometry is available."), muted, 13);
        if (a[15] == L"nile" || a[15] == L"canopic")
            articleParagraph(tr(L"Use the water or evidence map for the study zones."), mint, 13);
        bookSource(a[13], a[14]);
    } else if (e.category == 10) {
        const auto& r = records.at(byId.at(e.source));
        if (authored != directory.readings.end()) {
            movedText = true;
        }
        bookTag(r.period);
        articleProse(r.kind, muted, 13);
        if (!movedText)
            articleProse(r.text);
        if (authored != directory.readings.end() && e.key.starts_with(L"site-sahel-"))
            articleParagraph(tr(L"Source locality (as indexed)") + L"   ·   " + entryTitle(row), muted, 13);
        else
            articleProse(r.location, muted);
        if (fieldNotes.contains(r.id))
            articleProse(fieldNotes[r.id]);
        if (authored == directory.readings.end() ||
            none_of(authored->second.references.begin(), authored->second.references.end(),
                    [&](const auto& ref) { return ref.first == r.source && ref.second == r.url; }))
            bookSource(r.source, r.url);
        if (!r.dates.empty()) {
            bookTag(tr(L"Dated observations") + L"  ·  " + to_wstring(r.dates.size()));
            // Observation rows include bibliographic IDs such as a lake
            // name embedded in a citation. They are literal source text.
            for (auto& d : r.dates)
                articleParagraph(d.text, white, 13);
        }
    } else if (e.category == 11) {
        const auto& r = readings.at(e.sourceRow);
        bookTag(bookDates(to_wstring(r.start), to_wstring(r.end)));
        if (!movedText)
            articleProse(chinese ? r.local : r.note);
        bookSource(tr(L"Original study"), r.link);
    } else {
        indexBlock(e);
        if (!e.testimony.empty()) {
            bookTag(tr(L"Names in the sources"));
            articleParagraph(tr(L"Dates refer to the source or its assigned period. They do not establish "
                                L"everyday speech, exclusive use or precise first and last use."),
                             muted, 13);
            for (int k : e.testimony) {
                auto& a = directory.names[k];
                articleParagraph(bookDates(a[5], a[6]) + L"  ·  " + tr(a[7]), gold, 13, 600);
                if (!a[1].empty())
                    articleParagraph(directory.paired(e, a[1]), white, 18, 600);
                if (a[2] != a[1])
                    articleParagraph(directory.paired(e, a[2]), white, 15, 600);
                articleParagraph(languageName(a[3]) + L"  ·  " + tr(Gazetteer::bi(a[4])), mint, 13);
                articleProse(tr(Gazetteer::bi(a[10])), muted, 13);
                bookSource(a[8], a[9]);
            }
        }
        for (int k : e.works) {
            auto& a = directory.works[k];
            bookTag(bookDates(a[1], a[2]));
            articleProse(chinese ? a[4] : a[3], white, 16, 600);
            articleProse(chinese ? a[6] : a[5]);
            bookSource(a[7], a[8]);
        }
    }
    nameReferences(e);
    relatedEntries();
    if (e.key.starts_with(L"strait-") && directory.readings.contains(row))
        articleParagraph(
            tr(L"The point identifies the passage. It does not fix its former width, depth or shores."), muted,
            13);
    else if (researchFeature && !e.source.empty() && !directory.polarNotes.contains(e.key))
        articleParagraph(e.source, muted, 13);
    if (row < directory.physical || e.routed) {
        bookTag(tr(L"Geometry and limits"));
        if (e.shapes) {
            if (e.shapes > 1)
                articleParagraph(tr(L"Indexed parts") + L"   " + to_wstring(e.shapes), mint, 13);
            if (e.east > e.west || e.north > e.south) {
                auto length = [](double m) {
                    return m < 1000 ? decimal(m, 0) + L" m" : decimal(m / 1000, m > 100000 ? 0 : 1) + L" km";
                };
                if (e.north > e.south)
                    articleParagraph(tr(L"North to south") + L"   " + length((e.north - e.south) * Rad * Earth),
                                     white, 13);
                if (e.east > e.west && e.east - e.west <= 180)
                    articleParagraph(
                        tr(L"West to east") + L"   " +
                            length((e.east - e.west) * Rad * Earth * cos((e.north + e.south) * .5 * Rad)),
                        white, 13);
                if (e.category == 3)
                    articleParagraph(
                        tr(L"Index geometry may combine several reaches. These spans are not channel "
                           L"lengths or ancient boundaries."),
                        muted, 13);
            } else if (e.category != 3)
                articleParagraph(tr(L"Reference point only. The extent cannot be inferred from it."), muted,
                                 13);
        }
        if (e.source == L"GAUGE") {
            articleParagraph(tr(L"This is a reference location on the watercourse. Its ancient course and "
                                L"banks are unresolved."));
        } else if (e.category == 3 && e.source == L"NE-P") {
            articleParagraph(tr(L"The point locates the falls. Their ancient position and drop are unknown."));
        } else if (e.category == 3 && e.routed) {
            articleParagraph(
                tr(L"The network estimates a drainage route. Coastal branches and reaches under later "
                   L"impoundments may have followed different paths. Local widths are indicative."));
            bookSource(tr(L"Width reference") + L"   ·   GRWL · Allen & Pavelsky",
                       L"https://zenodo.org/records/18624542");
        } else if (e.category == 3) {
            articleParagraph(
                tr(L"The reference identifies the river. Its course is missing from the routed network."));
        } else if (e.category == 2 && e.source == L"NE-G") {
            articleParagraph(tr(L"This area identifies a group of lakes. Each basin needs its own evidence for "
                                L"ancient water levels and shores."));
        } else if (e.waterKind == 2) {
            articleParagraph(tr(L"Modern reservoir extent cannot establish an ancient lake."));
        } else if (e.category == 2) {
            articleParagraph(tr(L"The reference outline locates the lake. Its presence, water level and "
                                L"shoreline require evidence for each period."));
        } else if (e.shapes && (e.east > e.west || e.north > e.south)) {
            articleParagraph(tr(L"The mapped extent or anchor identifies a geographic feature. Its ancient "
                                L"limits and local conditions are unresolved without dated evidence."));
        }
        if (e.source.find(L"HL") != Str::npos)
            bookSource(
                tr(L"HydroLAKES water surface reference"),
                L"https://data.hydrosheds.org/file/technical-documentation/HydroLAKES_TechDoc_v10.pdf#page=14");
        if (e.source.starts_with(L"NE"))
            bookSource(L"Natural Earth · 1:10M",
                       L"https://www.naturalearthdata.com/downloads/10m-physical-vectors/");
        if (directory.gauges.contains(row))
            bookSource(directory.gauges.at(row).first, directory.gauges.at(row).second);
    }
}
