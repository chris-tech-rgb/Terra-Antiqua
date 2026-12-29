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
            continue;
        }
