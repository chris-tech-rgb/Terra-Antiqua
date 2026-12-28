# Documented sea journeys

The reference library contains twelve reported voyages. Reading an article leaves the map unchanged. The two article actions serve different purposes.

* **View voyage** adds the episode, enables its layer, pauses playback and frames the course at a representative year. It respects the current date filter and retains the rest of the list.
* **Add to comparison** keeps the year, camera and month. It enables **Cross-period**, so a journey from another time is visible alongside the current selection. Adding a voyage twice never creates a second copy. An entry already on the map offers **Remove from map**.

Use **+** in the lower-left list to browse the voyages. A previous search in the library does not filter this list. Click the name in a coloured row to open its article and frame all recorded calls and illustrative legs in the available map area. This keeps the month, year, date filter and other selections. If a voyage is outside the display window, use **Cross-period** to see it at the current date or **View voyage** to visit its representative year. The adjacent **×** removes only that voyage without changing the view. **Clear trips** empties the whole list, including other pages. Collapsing the list leaves the marks on the map. Switching off **Cross-period** limits drawing to the dates below and the 50–60 CE display window for Miletus to Tyre. Entries outside their window remain available for removal.

Hiding Sea voyages or the human geography group preserves membership. Removing a voyage clears its marks and click targets even after the layer is switched back on. Every session starts with an empty list. Only layer visibility is saved.

Numbers give the order of the places in the account. A place can be an island or an inland destination. Dashes in each journey’s colour trace an illustrative passage through modelled sea water. Short gaps between the line and the markers leave the uncertain approach to a harbour unspecified. Month selection changes the climate scenario without assigning either March or September to the journey.

## Sources and map dates

All dates in this first table are CE. The [Cambridge Companion to St Paul, chronology on p. xx](https://assets.cambridge.org/97805217/81558/frontmatter/9780521781558_frontmatter.pdf#page=19) orders the first journey before the council in 48/49 and the early Aegean crossing before the Corinth stay in 50–52. It places the final phase of the Aegean mission and the subsequent arrest in 56–57, and the journey to Rome in 59–60. The display windows are editorial approximations for finding individual journeys. The first two windows in particular have no precise endpoints in the source. No window implies repeated service or a documented sailing in every displayed year.

| Journey | Display window | View year | Evidence and interpretation |
|---|---:|---:|---|
| Seleucia to Salamis | 44–49 | 47 | [Acts 13:4–6](https://bible.usccb.org/bible/acts/13?29=) places the arrival on Cyprus at Salamis. The subsequent trip across the island is omitted from the sailing course. |
| Paphos to Perga | 44–49 | 47 | [Acts 13:13](https://bible.usccb.org/bible/acts/13?29=) identifies the destination. The line stops offshore, short of the inland city. |
| Troas to Neapolis | 48–51 | 50 | [Acts 16:11](https://bible.usccb.org/bible/acts/16) includes Samothrace. Its marker represents the island. |
| Troas to Mytilene | 56–57 | 57 | [Acts 20:13–15](https://bible.usccb.org/bible/acts/20) separates the ship’s movement from the overland journey to Assos. |
| Caesarea to Sidon | 59–60 | 59 | [Acts 27:1–3](https://bible.usccb.org/bible/acts/27) identifies the first call of the westbound journey. |
| Syracuse to Rhegium | 59–60 | 60 | [Acts 28:12–13](https://bible.usccb.org/bible/acts/28?28=) describes the onward passage from Sicily. Only this leg is shown. |
| Portus to Centumcellae | 417 | 417 | [Rutilius Namatianus, De reditu suo I.179–248](https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Rutilius_Namatianus/text%2A.html) describes sailing close to shore. The date follows [Sailing Along the Coast of North Etruria, §3](https://doi.org/10.1007/978-3-031-23133-9_8). |

## Additional crossings and coastal passages

Four more passages use English editions of first-person or historical narratives. Together with the earlier seven and Miletus to Tyre, the map offers twelve selections. Single-year display choices locate episodes in time. Arrian's date in particular is approximate.

| Display year | Passage | What the source supports |
|---|---|---|
| 48 BCE | Brundisium to Palaeste | [Civil War III.6–7](https://topostext.org/work/135#3.6) gives the departure and following-day landing. The shore marker cannot identify an exact beach. |
| 47 BCE | Lilybaeum to Hadrumetum | [African War 1–3](https://topostext.org/work/646#2) describes leading vessels passing Clupea and a North African Neapolis. Amber squares mark these coastal landmarks. Neither is a reported landing. This Neapolis has a separate record from the northern Aegean port. |
| 46 BCE | Utica to Caralis | [African War 98](https://topostext.org/work/646#98) describes a two-day passage. The line leaves the historical harbour approach at Utica open. |
| About 131 CE | Trapezus to Apsarus | [Arrian, Periplus 4–9](https://topostext.org/work/203#4) describes Hyssus and shelter at Athenae along the Black Sea. The displayed passage ends at the fort of [Apsarus](https://pleiades.stoa.org/places/857032). The account then continues towards the Phasis. |

## Geography and verification

Each article credits the individual [Pleiades](https://pleiades.stoa.org/) gazetteer entries for the representative points, adapted from the 2026-12-21 release and the local settlement index. [Pleiades contributors, CC BY 3.0](https://pleiades.stoa.org/credits). These are place references, independent of the control points drawn offshore. Source references in the article retain that distinction. The sketches indicate a possible direction of travel and have no navigational purpose.

The hidden-window checks in `src/sea_test.h` cover the article action, selected year, visible places, link target, visibility before and after the window and restoration of Miletus. The test samples each new curve at nominal 80 m steps against the renderer. Screen rendering independently breaks the line at any sample outside the marine mask. This checks consistency with the modelled coastline only. It cannot establish the original water route.
