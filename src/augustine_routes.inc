                // Return from Carthage to Thagaste. Resume almost three years
                // later in the opposite direction to the southern road junction.
                for (int id : {-1461,-1460,-1459,-1405,-1404,-1403,-1402,-988,-987,-985,-986,
                               -983,-984,-982,-1411,-1412,-1410,958,-1508,-1507,-1506,-1505,
                               -1504,-1503,-1501,-1502,-1500,-1423})
                    road(id, 4);
                for (int id : {-1424,-1422,-1006,1007,-1462})
                    road(id, 4);
                // One possible inland journey in 418. No line from Carthage
                // (411) or back to Hippo (430). No inferred intermediate visits.
                for (int id : {626,627,913,615,-624,-622,-623,-620,-621,-618,-619,-617,514,
                               -521,-522,-520,-519,-863,-492,-491,-490,837,484,-931,-930,-929,
                               -928,422,-359,-358,-357,360,362,361,363,372,-799,-800,-373,-309,
                               -308,-267,-324,-256,-257,-258,-259,-255,-253,-254,-250})
                    road(id, 5);
