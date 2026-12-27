# Offline research editions

## Optional catalogue and coastal extensions

Keep these files inside the candidate edition. They do not replace user preferences.

- The UTF-8 file `index-names.tsv` has tab-separated fields `id role form zh source url` in that order. Each row binds to one object. A `title` pairs an exact catalogue heading with an attested localized name. A `reference` has the same requirements but makes a later name searchable only. An `alias` pairs one exact alternative with its equivalent. A `variant` leaves form empty and contributes a local search key. A translation cannot establish ancient usage. Preserve authentic unpaired forms and separate dated witnesses. Keep translations and third-party records outside the repository.
- Import both [seabed tables](undersea.md) or both [tectonic tables](plates.md) before adding localized rows for those objects. Map labels and searches resolve the same identifiers.
- Add the [marine source weights and trace flags](sea-ice.md) with the seasonal extension. The coastline and freshwater mask retain control of display.
- [Tidal scenarios](yellow-mouths.md) use signed drawing distances. The ordinary historical lake grids use elevations. Keep them separate.

With these optional data installed, use the individual test arguments `--verify-names`, `--verify-ocean` and `--verify-mouths`. Use a separate TERRA_TEST_OUTPUT directory for each release. Review the expected inventory for new snapshots. Tests cover every record's indexed forms, bilingual input, individual Trench labels, queries against source geometry, a seabed profile, changing water routes, playback, panning and terminal crossings. They cannot validate the historical accuracy of a shoreline.

[editions.py](../tools/editions.py) packages a local research snapshot, checks it against the intended base data and switches between installed snapshots. It uses Python 3.11 or later and the standard library. It neither downloads data nor runs any program supplied by an edition.

## Prepare and inspect

Use a separate staging directory. Point `--data` at the application's existing Data directory. The examples assume the current directory is the source tree. Quote paths containing spaces.

```sh
python -B tools/editions.py create ../Stage --version trial_1 --data ../Data --scope "River, lake and name scenarios, 1000 BCE to 500 CE" --source "Research tables, first local revision"
python -B tools/editions.py validate ../Stage --data ../Data
python -B tools/editions.py preview ../Stage --data ../Data
```

`create` writes or replaces only the staging `manifest.json` following validation. Repeat `--source` for additional source names and releases. Supply precise revision identifiers where known. The default note points to embedded source tables and object provenance. The tool collects individual URLs from all included citation columns. Source notes complement the attributions and licensing statements for the underlying datasets.

`validate` reconstructs the inventory from the staged data and compares it with the manifest. `preview` also verifies the selected installed edition and reports file additions, removals, changed digests, byte sizes, row counts and metadata changes. With no selector, preview treats the base as having no edition files. A removal in this report means a file would be absent from the incoming research snapshot. It does not delete the previous edition or any base data. Preview and validation make no file changes.

`--data` can be omitted for creation or validation if any needed base tables are available beside the staged files. For a release, validate against the actual target base. In particular, article links to site records need the corresponding `records.tsv`. A staging copy of a base table never becomes part of the edition.

## Install and switch

```sh
python -B tools/editions.py install ../Stage --data ../Data
python -B tools/editions.py verify --data ../Data
```

Installation checks the incoming snapshot, copies only validated research files into a temporary directory under `Data/editions`, verifies the copy, renames it to the final version and atomically replaces `Data/editions/current.txt`. The selector holds a single ASCII version and a newline. Restart the application to read the selection. Use one installer at a time. A failed verification leaves the selection unchanged. If writing the selector fails after the copy succeeds, the installed version remains available for later selection.

Use a new version key for a correction or a competing interpretation. Keys have 1 to 128 ASCII letters, digits, underscores or hyphens. Reserved device names and conflicts differing only in case are rejected. Installed versions are never overwritten. The following example prepares an alternative and selects it only after inspection.

```sh
python -B tools/editions.py create ../Alternative --version trial_2 --data ../Data --scope "Alternative lake scenario" --source "Research tables, second local revision"
python -B tools/editions.py preview ../Alternative --data ../Data
python -B tools/editions.py install ../Alternative --data ../Data --no-activate
python -B tools/editions.py verify --data ../Data --version trial_2
python -B tools/editions.py rollback --data ../Data --version trial_2
python -B tools/editions.py rollback --data ../Data --version trial_1
python -B tools/editions.py verify --data ../Data
```

`rollback` can select any installed version. It verifies the target before writing the selector, even when the currently selected version is damaged. `verify` checks the selected version by default and accepts an explicit version without switching. A failure returns a nonzero process status.

For a replacement, add `--supersedes trial_1` to the creation command. This option is repeatable. Leave it out for independent interpretations. A supersession declaration documents provenance. It neither forces an upgrade nor implies scientific priority. Duplicates and self-references are rejected. When a base is supplied, creation, validation, preview and installation also trace installed predecessors to reject cycles. A prior release may be archived elsewhere.

## Research file boundary

Each version lives in `Data/editions/<version>/` with its own `manifest.json`. Versions are complete, independent research inventories. They share the base geography and evidence catalog. Missing optional tables do not inherit rows from other versions.

| Contents | Eligible files |
| --- | --- |
| Required physical index and river network | `objects.bin`, `objects.tsv`, `objects-labels.tsv`, `river-network.tsv`, `river-ids.tsv` |
| Extra features and relations | `supplementary-objects.tsv`, `research-objects.tsv`, `gauge-sources.tsv`, `object-links.tsv`, `article-links.tsv` |
| Historical evidence | `attestations.tsv`, `witnesses.tsv`, `hydraulic.tsv`, `changes.tsv` |
| Channel alternatives | `channels-dated.tsv`, `channels-east.tsv`, `channels-other.tsv` |
| Replacement masks | `exclusion-dutch.tsv`, `exclusion-east.tsv`, `exclusion-other.tsv` and their referenced `.u8` files |
| Lake states | `basins.tsv`, `lakes-dated.tsv` and their referenced `.i16` files |
| Optional presentation and credits | `directory-language.tsv`, `edition-sources.tsv` |

The inventory uses fixed table names and follows only single-component grid names from the relevant tables. It skips unrelated staging files, unreferenced rasters and all subdirectories. Legacy terrain edits, base hydrology, records, maps, executables and user preferences stay separate. Unexpected files in a completed installation fail verification. Paths in the manifest cannot expand the allowlist. Selected files must be regular files and cannot be symbolic links or Windows reparse points.

## Verification boundaries

- The manifest schema is `terra-antiqua-research-1`. Metadata includes the version, geographic and chronological scope description, source notes, declared supersessions, extracted citation URLs and referenced base IDs. Every file has a byte count and SHA-256 digest. Tables include a data-row count. Identical inputs and metadata yield the same manifest without a build timestamp.
- [Gazetteer geometry](gazetteer.md) must agree with the number of physical objects. The validator checks binary offsets, references, part ranges, vertex bounds and object coverage. It checks unique IDs, coordinates, network row alignment, per-vertex scales and the base label count when available.
- The base catalog supplies `site-<id>` from `Data/records.tsv`. If a translated table exists, its IDs must agree. The water studies in `Data/engineering/hydro-notes.tsv` use `study-<longitude>-<latitude>-<startYear>` with the original text of the three values. A collision adds the one-based data row number after another hyphen. These identifiers are validated against the target base on each install or selection.
- Evidence, change targets, links and gauges must reference existing entries. Article markup accepts `[[identifier:label]]` or `[[identifier|label]]`. The validator rejects malformed links and a mention assigned to different targets on one page. It checks HTTP or HTTPS URL syntax offline. The [name record rules](ancient-names.md) allow undated evidence and dates outside the display interval. No year zero is accepted.
- Dated surfaces use increasing geographic bounds and exact grid sizes. Each signed decimetre sample takes two bytes, and each mask sample takes one. The lake level is in metres or the exact token `exposed` for an exposed lakebed scenario with no inferred water level. Both forms require a valid grid. A lake or basin can link through its `change-<id>` article where its physical feature already has another key. The same lake cannot have overlapping states in one edition. At most eight lake grids can be active together. Channel branches can overlap in time. Each exclusion must match a channel system and interval and target mapped river IDs.
- Checksums detect differences relative to the supplied manifest. The tool cannot authenticate the publisher, assess source reliability, test URL availability, infer missing dates or prove that a reconstructed shore or channel is accurate. Use a trusted source for an incoming snapshot and preserve its scientific documentation.

## Reviewing a revised shoreline or harbour

Keep the [port records and surface states](reading-the-water.md), article links, provenance and affected depth grids in the same candidate edition. A dated basin should agree with its row in `harbour-stages.tsv`. The file `surface-modes.tsv` distinguishes modelled, inferred, exposed and unknown stages. A grid used to identify a basin in an unknown period does not establish an exposed bed. Regenerate `lake-suggestions.tsv` after changing the underlying polygons. A candidate label anchor still has to fall on the active lake.

Run the [year and screen checks](screen-coverage.md) and the [feature inventory](coverage-inventory.md). Review changes against the prior edition in separate output folders before activation. Keep the previous executable outside the application directory when a schema change also requires a newer reader. Selecting the previous edition restores research data only.

## Reference acceptance run

The offline build with the full optional catalogue contained 40,042 entries. The test read back 79,289 populated forms across titles, aliases, evidence and supplied index rows. These are not distinct strings. The four spellings used in the bilingual Anatolia check each matched the same ID once in both interfaces. An unverified translation stays absent. All 39 Trench entries could place an individual label at a 590 km camera distance without a selected record. A source point alone conveys neither a mapped channel nor an area.

At each of four representative lower-river mouths the test followed the active links, checked the reconstructed downstream crossing and inspected the overlap with the marine surface. The 231 samples across those crossings included 143 channel and 88 tidal samples, with zero dry samples. These sums apply only to those four tests. A separate image check on the installed natural views tested for an eight-connected water-colour component between an upstream channel pixel and the interior of each interpreted tidal zone. This tests visible continuity, not the authenticity of a branch or precise shoreline.

Compare the ten common motion paths independently of the additional plate path. In a hidden 1920 by 1080 hardware Direct3D run with a GeForce RTX 5050 Laptop GPU, both builds had a median interval around 16.7 ms and a 95th percentile around 16.8 ms across 624 common frames. Five frames in each run exceeded 33.33 ms. The longest intervals were about 99 ms before and 104 ms after. The separate 60-frame marine margin path stayed below 17 ms in this run. These timings include submission and presentation waits, not physical display latency. Local terrain loads can still cause long frames.
