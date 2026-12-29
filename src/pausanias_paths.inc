        if (record.account == Gazetteer::PersonRecord::Pausanias) {
            // Independent approaches from Piraeus and Phalerum. No port-to-port voyage.
            road(2616, 0);
            for (int id : {-2619, -2617})
                road(id, 0);
            // Sacred Way west from Athens, followed by the road from Eleusis to Megara.
            for (int id : {2612, 2613, 2614, 2615, -2611, -2610, -2609, -2608})
                road(id, 1);
            // One possible corridor via Cleonae. No spurs to nearby sanctuaries or Mycenae.
            for (int id : {2454, 2457, 2456, 2465, 2472, 2473, 2470, 2471})
                road(id, 2);
            continue;
        }
