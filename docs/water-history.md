# Reading water history on the globe

For the current edition read [the surface states and their limitations](reading-the-water.md) and [the revised 16,576-row network](assembly.md). The original examples below illustrate how to assemble the earlier release.

Open **Directory → Geographic changes**, select a study and scroll to **View on globe**. The first and second date buttons pause playback, return to the same view and select study windows. They restore standard vertical scale and enable the relevant inferred water. Only the Nile schematic entries select Water automatically. Use the slider or playback for other dates. A single button opens one interpretation. With no dated geometry the page offers only an index position.

The right drawer is an offline reference. Reading, searching and following a link never change the map. A selected title, date range, aliases, sources, order, scroll position and history remain independent of the year. **Locate** centres the index position. **Map profile** opens the left transect, which is time dependent. **Ctrl+click** samples the map directly. A geographic centre can lie away from the spot clicked on a long reach. A nearby index or matching source shape does not prove ancient occupation of that location.

## Repeatable comparisons

| Search | Dates | What to inspect |
| --- | --- | --- |
| Yellow River | 200 BCE and 200 CE | Near 115.42 E, 35.95 N the earlier course runs north and the later one bends east. A gap during the Huzi breach is documented separately. The change after 11 CE includes a transition. |
| Rhine and Meuse | 300 BCE and 300 CE | Near 4.92 E, 52.01 N compare Linschoten and the emerging Lek. Parts of the older drainage remain active. |
| Fucino | 250 BCE and 300 CE | The high basin contracts after partial drainage. Two additional stages are available at 800 BCE and 100 CE. Full historic drainage falls outside the timeline. |
| Lop Nur | 200 and 430 CE | A disputed water envelope switches to an exposed-bed interpretation. The dated samples do not prove loss of every pool. |
| Bodele | 450 BCE | A connected water-level sensitivity experiment. An earlier interval is unknown. A later low floor represents possible water. |

These views are retrieved from the active edition. Without the corresponding optional data, the source repository alone cannot reproduce a particular offline installation. The atlas also links the earlier installations of Longmu Co, Lago Menor, Swedish uplift, Greenland ice, Kameni and Ravenna to their own comparisons. The two lower Nile diagrams cover different areas and dates. The evidence and water styles display them as interpreted zones, never a continuous track of an avulsion. The published Tyre alternatives concern the same period and select different interpretations.

### River states

See the [Yellow River reconstruction](yellow-channels.md) and [Dutch channel belts](rhine-channels.md). Each active window supplies coordinates, an illustrative width, a status and a mask for replacing selected background reaches. The renderer takes the union of all matching branches. It preserves shared terminals and rounds intermediate corners inside the source triangles. A tentative branch receives a weaker cartographic footprint. This does not quantify confidence.

A channel whose half-width spans at least 0.55 of a local texture cell gets a separate water field. The projected centre samples the existing relief and guides the cross section on near-level ground. A height difference of 1 to 3 metres progressively disables this adjustment. Outside the local vertical storage interval of ±256 m the adjustment is skipped. These are renderer safeguards. They imply no measured depth or discharge. Unresolved reaches retain a minimum legible symbol. Both the shader and the profile distinguish an indicative channel from lake bed elevations. Press **R** to hide interpreted channels.

[Inland continuity](inland-links.md) and [marine contacts](ocean-links.md) precede a regional reconstruction. A delta classification warns about mobility without suppressing an entire river. The earlier HydroAtlas1 build combines 9,237 original rows, 6,983 supplemental inland paths and 135 terminal contacts. Of these short-distance receiver matches, 134 insert an anchor at a contact and 113 have an estimated small join. Other unmatched gaps remain. The 2,388 tidal hints and 60 three-arm matches use [GRWL](https://zenodo.org/records/18624542) as width guidance. The latter compare the directions at unique three-arm junctions, taper the matched widths and preserve the original path. Source rows, endpoints and feature keys stay aligned. Refer to [the earlier controls and limitations](water-surfaces.md). Modern geometry can differ from a river in antiquity.

### Lake states

Fucino uses [four bounded levels](dated-lakes.md). Two other experiments use NOAA [ETOPO 2022](https://www.ncei.noaa.gov/products/etopo-global-relief-model) 30 arcsecond relief. The build filters the terrain, subdivides it for contouring, takes only the connected component from a basin seed and retains a narrow valid dry rim. At an invalid neighbour the reader normalizes by the remaining interpolation weights. No-data values must never become underwater cliffs.

- [Shao et al. (2022)](https://doi.org/10.1016/j.ejrh.2022.101002), table 1 and figures 3–6. The nominal 792 m strandline covers about 15,324 square kilometres on this relief model. A trial at 790.5 m gives 11,820 square kilometres, closer to the published 11,602. Windblown sediment samples 10 and 12 lie in the high footprint, while site 4 lies about 0.68 km outside. Neither area fit nor spot checks guarantee an accurate shore. The upper extent from 202 BCE to 149 CE, disputed extent from 150 to 359 CE and exposed scenario from 360 to 470 CE are display conventions for the study interpretation. The explicit exposed state supplies no invented water level.
- [Armitage et al. (2015)](https://doi.org/10.1073/pnas.1417655112), figure 1c and supplement. CH62 is a delta deposit dated to about 2,400 years ago. The model tests its 185 m elevation in the northern basin over a 550–350 BCE display window. It yields about 8,635 square kilometres and misses the sample by roughly 5.6 km. The mismatch matters. Local topographic change, datum differences and the height of sediment above water all limit the estimate. There is no programmed terminal drying.

## Preparation

Build the base relief, physical labels and engineering data as described in the [main guide](../README.md). Use a fresh staging folder with a copy of the engineering inputs. Keep the original, unmodified order of source axes. Acquire the GRWL archive through the linked release. Follow the two contact guides above to create the supplemental files. From the repository root, with the Python dependencies listed in those guides, run:

```powershell
python tools/river_network.py ../Stage/channel-form.tsv ../Candidates/inland-links.tsv ../Candidates/ocean-links.tsv ../TerraCache/GRWL_summaryStats_V01.02.zip ../Candidates/network.tsv
python tools/junction_widths.py ../Candidates/network.tsv ../TerraCache/GRWL_summaryStats_V01.02.zip ../Stage/river-network.tsv
python tools/gazetteer.py --pack ../Stage --names ../TerraCache/names --water ../TerraCache/waterways
python tools/rhine_channels.py --cache ../TerraCache/rhine --pack ../Stage
python tools/yellow_channels.py --pack ../Stage
python tools/basin_stages.py ../Data ../Stage
python tools/dated_lakes.py --cache ../TerraCache/Fucino --output ../Stage
```

Use the width adjustment once on the unmodified intermediate network. Inspect the junction audit before accepting it. Copy the three English [example tables](../examples/water-history) to the fresh staging folder containing the generated files. Leave out rows for unsupported optional scenes, or supply their corresponding layers. The example text repeats English in secondary fields to keep this source tree monolingual. Full translations, local crosswalks, licensed archives and additional research records stay outside the repository. Follow [name imports](ancient-names.md), [index preparation](gazetteer.md) and the [version workflow](editions.md) to validate the folder, inspect the changes, install and revert.

### Updating an entry

All text tables have a header, tab separators and UTF-8 data. Use stable identifiers. Keep dates inclusive with negative years for BCE and no year zero. Add explicit links such as `[[river-105:Rhine]]` in the body. For legacy study prose the three columns of `article-links.tsv` are the owning ID, exact mention and destination ID. Use a reviewed binding per article and language. A source URL always opens externally. A change targets one or more IDs separated by a vertical bar. The first and second years are optional comparison dates. Its `model` is a short scene key. Additional lake rows in `lakes-dated.tsv`, channels in `channels-other.tsv` and replacement grids in `exclusion-other.tsv` can be introduced without a new shader. Associate each new system with a `change-` article using the system key. An exposed bed requires a real grid and the literal `exposed` in the level column. Store competing interpretations as separate named editions when they require different geometries for the same years.

Run `--verify-directory` and `--verify-history` for the full reference edition and `--verify-edition` for the shorter Fucino replay. Tests use a hidden native window. `TERRA_TEST_OUTPUT` redirects captures. `TERRA_TEST_EDITIONS` selects a separate editions directory for a trial. The normal program ignores these overrides. Review the captured views, particularly river junctions and map edges. Passing a pixel or checksum comparison cannot validate the underlying reconstruction.
