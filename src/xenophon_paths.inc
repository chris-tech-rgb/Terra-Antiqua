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
            continue;
        }
