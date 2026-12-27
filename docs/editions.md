# Offline research editions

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
