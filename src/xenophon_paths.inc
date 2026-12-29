        if (record.account == Gazetteer::PersonRecord::Anabasis) {
            // Herodotus 5.54 attests the connection. The alignment is a much later
            // comparison, starting outside Ephesus and leaving the sea leg open.
            for (int id : {6667, 6669, 6670, 6668, 6671, 6672, 6673})
                road(id, 0);
            // Anabasis 6.1-2. No course from Heraclea to Calpe: that voyage
            // belonged to a different party.
            offshore(1, {{37.910,41.058}, {37.870,41.165}, {37.754,41.197}, {37.493,41.228},
                         {37.164,41.344}, {36.842,41.500}, {36.423,41.566}, {36.218,41.714},
                         {36.067,41.810}, {35.795,41.869}, {35.505,41.857}, {35.310,41.995},
                         {35.245,42.115}, {35.115,42.121}, {35.052,42.114}});
            offshore(1, {{35.046,42.114}, {34.960,42.153}, {34.747,42.079}, {34.438,42.050},
                         {34.077,42.106}, {33.712,42.079}, {33.407,42.106}, {33.146,42.059},
                         {32.830,41.981}, {32.513,41.899}, {32.091,41.722}, {31.765,41.566},
                         {31.503,41.428}, {31.371,41.367}});
            // Parium is inferred in 7.2.7-8. The attempted departure of
            // the army from Perinthus was blocked. No return leg follows.
            offshore(2, {{27.070,40.505}, {27.230,40.569}, {27.398,40.646},
                         {27.503,40.769}, {27.634,40.858}, {27.908,40.928}});
            // One possible approach to Pergamum. No pin for Certonus.
            for (int id : {-6930, -6929, -6931, -6928})
                road(id, 2);
            // Editorial directions in the Maeander and Lycus valleys, through
            // the Taurus and around the head of the gulf. No Thapsacus crossing.
            corridor(3, {{28.0403,38.4883}, {28.206,38.486}, {28.383,38.422}, {28.523,38.333},
                         {28.631,38.222}, {28.765,38.114}, {28.859,38.034}, {28.94,37.953},
                         {29.075,37.88}, {29.187,37.835}, {29.26,37.787}});
            corridor(3, {{29.26,37.787}, {29.393,37.822}, {29.588,37.865}, {29.704,37.929},
                         {29.857,37.998}, {30.035,38.015}, {30.172,38.070}});
            corridor(3, {{34.588,37.551}, {34.65,37.476}, {34.721,37.433}, {34.796,37.344},
                         {34.786,37.285}, {34.802,37.187}, {34.866,37.063}, {34.896,36.914}});
            corridor(3, {{34.896,36.914}, {35.12,36.941}, {35.32,36.994}, {35.58,37.005},
                         {35.79,37.021}, {36.077,37.058}, {36.164,36.984}, {36.157,36.854}});
            // Anabasis 1.5. Downstream orientation, east of the Euphrates.
            corridor(3, {{39.35,35.86}, {39.68,35.60}, {40.1,35.43}, {40.36,35.24}, {40.68,35.07},
                         {40.90,34.80}, {41.13,34.50}, {41.47,34.44}, {41.88,34.47}, {42.26,34.44},
                         {42.54,34.23}, {42.7,33.9}, {42.92,33.70}, {43.25,33.5}});
            // Anabasis 2.4 and 3.4. The northern mountain passes remain open.
            corridor(4, {{44.2,34.10}, {43.995,34.26}, {43.77,34.47}, {43.57,34.84},
                         {43.53,35.12}, {43.36,35.30}, {43.32,35.60}, {43.48,35.90}});
            corridor(4, {{43.332,36.10}, {43.30,36.185}, {43.215,36.283}, {43.16,36.36},
                         {43.15,36.57}, {42.89,36.77}, {42.71,36.93}, {42.58,37.10}});
            // Later road comparisons only. First west from Amphipolis, then
            // south through Thessaly. The last group follows Diogenes 2.53.
            for (int id : {-2993,-2988,-2987,-2986,-2985,-2982,-2842,-2841,-2798,-2797,-2796,-2795})
                road(id, 5);
            for (int id : {-2406, -2407})
                road(id, 6);
            continue;
        }
