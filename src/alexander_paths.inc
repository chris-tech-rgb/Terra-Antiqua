        if (record.account == Gazetteer::PersonRecord::Alexander) {
            // Arrian 1.11 assigns the Sestos–Abydos ferry to Parmenion's troops.
            // Use only the inland part of the later Sestos–Elaious corridor.
            const auto approach = directory.network.find(3151);
            if (approach != directory.network.end() && approach->second.grade <= 1) {
                const auto& line = approach->second.points;
                auto first = std::find(line.begin(), line.end(), SeaPoint{26.3359102, 40.155362});
                auto last = std::find(first, line.end(), SeaPoint{26.2261685, 40.0960452});
                if (last != line.end() && first != last)
                    traces.push_back({3151, vector<SeaPoint>(first, last + 1), 0});
            }
            // Mid-channel only. The Port of the Achaeans remains unplaced.
            offshore(0, {{26.222, 40.040}, {26.222, 40.034}, {26.221, 40.029},
                         {26.219, 40.024}, {26.216, 40.019}});
            // Arrian 3.1 gives the endpoints. Stop before the alternatives
            // along the lagoon and inland, leaving the delta channels open.
            for (int id : {3400, 3401, 1934, 1941})
                road(id, 1);
            // Arrian 3.3–5. The westbound coastal and inland comparisons
            // use later roads. The two accounts of the return diverge.
            for (int id : {2083, 2087, 2086, 2095, 2097})
                road(id, 2);

            // Arrian 1.17-18 and 2.3-4,15. Borrow short stretches of later
            // roads near Sardis, Ancyra, the Cilician Gates and Sidon.
            for (int id : {-6673, -6672, -6671, -6668, -6670, -6669, -6667,
                           -6077, -6076, -6074, -6075, -5285, -5284, -5282,
                           -5283})
                road(id, 3);
            // Arrian 2.4 gives the broad heading across Cappadocia. Show
            // only the uplands between the Halys and the Cilician approach.
            corridor(3, {{33.483,39.443}, {33.610,39.342}, {33.699,39.192},
                         {33.831,39.018}, {33.991,38.814}, {34.074,38.665},
                         {34.117,38.494}, {34.218,38.340}, {34.440,38.178},
                         {34.583,38.059}, {34.613,37.903}, {34.601,37.772}});
            // The coarse water mask covers parts of the Sidon shore.
            // Keep only the southern section of the later Tyre approach.
            const auto tyre = directory.network.find(4850);
            if (tyre != directory.network.end() && tyre->second.grade <= 1) {
                const auto& line = tyre->second.points;
                auto cut = std::find(line.rbegin(), line.rend(), SeaPoint{35.2677519, 33.4130152});
                if (cut != line.rend() && cut + 1 != line.rend())
                    traces.push_back({-4850, vector<SeaPoint>(cut, line.rend()), 3});
            }

            // Arrian 3.16-18, Bosworth's campaign map. Schematic eastward
            // approaches across the lowlands, stopping before the Zagros.
            // Leave the Tigris crossing and the Persian Gates unresolved.
            corridor(4, {{44.52, 32.57}, {44.70, 32.59}, {44.86, 32.57}, {45.02, 32.56},
                         {45.19, 32.51}, {45.35, 32.45}, {45.49, 32.42}, {45.61, 32.40}});
            corridor(4, {{46.22, 32.42}, {46.35, 32.40}, {46.51, 32.41}, {46.64, 32.40}});
            corridor(4, {{46.87, 32.34}, {46.92, 32.32}, {47.10, 32.31}, {47.22, 32.28}, {47.40, 32.23}});
            corridor(4, {{48.33, 32.17}, {48.48, 32.13}, {48.61, 32.06}, {48.73, 32.01},
                         {48.87, 31.98}, {48.99, 31.91}, {49.11, 31.85}, {49.19, 31.77},
                         {49.26, 31.68}, {49.36, 31.57}, {49.45, 31.49}});

            // Arrian 3.19-25. Head east across Media, then skirt the
            // desert margin. Avoid the disputed defile and Hyrcanian city.
            corridor(8, {{48.61, 34.84}, {48.75, 34.88}, {48.87, 34.91}, {49.06, 35.01},
                         {49.23, 35.08}, {49.46, 35.12}, {49.66, 35.12}, {49.88, 35.09}});
            corridor(8, {{50.50, 35.14}, {50.63, 35.28}, {50.80, 35.41}, {51.01, 35.49},
                         {51.19, 35.54}, {51.36, 35.58}});
            corridor(8, {{51.55, 35.55}, {51.67, 35.51}, {51.79, 35.48}, {51.92, 35.44},
                         {52.00, 35.40}, {52.10, 35.36}});
            corridor(8, {{52.50, 35.29}, {52.70, 35.28}, {52.89, 35.34}, {53.06, 35.40},
                         {53.21, 35.49}, {53.40, 35.58}, {53.57, 35.66}, {53.71, 35.75}});
            // Arrian 3.25-28. Approach to the Herat oasis from the north,
            // then south through the Shindand basin and the Farah plain.
            corridor(8, {{61.48, 35.61}, {61.56, 35.46}, {61.67, 35.28}, {61.78, 35.13},
                         {61.80, 34.96}, {61.85, 34.80}, {61.93, 34.66}, {62.03, 34.52}});
            corridor(8, {{62.12, 34.24}, {62.09, 34.09}, {62.02, 33.90}, {61.97, 33.76},
                         {61.98, 33.60}, {62.08, 33.43}, {62.14, 33.31}, {62.21, 33.17}});
            corridor(8, {{62.25, 32.90}, {62.24, 32.82}, {62.20, 32.75}, {62.15, 32.67},
                         {62.12, 32.57}, {62.11, 32.47}});
            // Indicative approaches in Arachosia and the Kabul basin.
            // Neither the Helmand crossing nor the Hindu Kush pass is fixed.
            corridor(8, {{64.63, 31.55}, {64.81, 31.51}, {65.01, 31.50}, {65.25, 31.53},
                         {65.47, 31.57}, {65.60, 31.59}});
            corridor(8, {{65.75, 31.62}, {65.93, 31.65}, {66.13, 31.71}, {66.34, 31.82},
                         {66.50, 31.93}, {66.74, 32.02}, {66.95, 32.18}, {67.15, 32.34},
                         {67.32, 32.50}, {67.49, 32.66}, {67.61, 32.80}, {67.77, 32.95}});
            corridor(8, {{69.15, 34.55}, {69.13, 34.65}, {69.16, 34.76}, {69.19, 34.85},
                         {69.24, 34.92}, {69.28, 34.96}});

            // Arrian 3.29-30, 4.4. West along the northern piedmont,
            // then north to the Oxus. Resume beyond the mountains near
            // Maracanda, heading east through the low Jizzakh approach.
            corridor(5, {{68.68, 36.65}, {68.54, 36.62}, {68.37, 36.63}, {68.19, 36.69},
                         {68.04, 36.72}, {67.87, 36.71}, {67.65, 36.68}, {67.50, 36.69},
                         {67.34, 36.73}, {67.20, 36.72}, {67.08, 36.74}, {66.98, 36.75}});
            corridor(5, {{66.91, 36.83}, {66.91, 36.89}, {66.89, 36.95}, {66.87, 37.00},
                         {66.85, 37.06}, {66.84, 37.11}, {66.85, 37.17}, {66.86, 37.22}});
            corridor(5, {{67.12, 39.74}, {67.20, 39.77}, {67.36, 39.82}, {67.49, 39.88},
                         {67.62, 39.95}, {67.76, 40.03}, {67.87, 40.11}, {68.02, 40.14},
                         {68.19, 40.16}, {68.37, 40.18}, {68.56, 40.19}, {68.72, 40.22},
                         {68.90, 40.23}, {69.06, 40.20}, {69.23, 40.21}});

            // Arrian 5.8-9,20-21,29. General eastbound headings between
            // river valleys. No crossing pin, return alignment or altar site.
            corridor(6, {{72.89, 33.70}, {72.98, 33.63}, {73.04, 33.56}, {73.10, 33.47},
                         {73.17, 33.36}, {73.21, 33.28}});
            corridor(6, {{73.26, 33.19}, {73.28, 33.16}, {73.37, 33.06},
                         {73.47, 32.97}, {73.53, 32.91}});
            corridor(6, {{73.73, 32.79}, {73.83, 32.74}, {73.91, 32.70}, {73.99, 32.67},
                         {74.06, 32.64}, {74.13, 32.60}});
            corridor(6, {{74.32, 32.49}, {74.36, 32.42}, {74.38, 32.33}, {74.40, 32.23},
                         {74.44, 32.13}, {74.49, 32.04}, {74.51, 31.96}});
            corridor(6, {{74.66, 31.76}, {74.74, 31.73}, {74.82, 31.68}, {74.91, 31.64},
                         {75.00, 31.61}, {75.10, 31.59}, {75.19, 31.55}});

            // Arrian 7.7. Preserve separate modern Tigris reaches and
            // their vertices, leaving both the lower course and Opis open.
            const int tigris = directory.find(L"river-120");
            if (tigris >= 0 && gfx.networkPaths.size() == directory.river.size()) {
                for (size_t k = 0; k < directory.river.size(); ++k) {
                    if (directory.river[k] != tigris) continue;
                    const auto& offsets = gfx.networkPaths[k].offsets;
                    if (offsets.size() < 2 || offsets.back() > gfx.drainage.size() ||
                        offsets.front() >= offsets.back()) continue;
                    vector<SeaPoint> points;
                    auto finish = [&]() {
                        if (points.size() >= 2) {
                            if (points.front().second > points.back().second)
                                reverse(points.begin(), points.end());
                            traces.push_back({-3000000 - int(k), std::move(points), 7});
                        }
                        points.clear();
                    };
                    auto append = [&](double x, double y) {
                        if (y >= 31.60 && y <= 32.94 && x >= 44.7 && x <= 47.4)
                            points.emplace_back(x, y);
                        else
                            finish();
                    };
                    for (auto j = offsets.front(); j < offsets.back(); ++j) {
                        const auto& s = gfx.drainage[j];
                        if (j == offsets.front()) append(s.x, s.y);
                        append(s.a, s.b);
                    }
                    finish();
                }
            }
            continue;
        }
