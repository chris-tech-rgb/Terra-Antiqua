# Assemble the river edition

[assemble_waterways.py](../tools/assemble_waterways.py) joins already screened reference geometry and identifiers for this edition. It requires only Python 3.11 or later. Pass an output directory that does not exist. The builder refuses to overwrite a previous result.

```sh
python -B tools/assemble_waterways.py --junctions COMPLETE --outlets OUTLETS --caspian CASPIAN --objects BASE/research-objects.tsv --tail-objects ADDITIONAL.tsv --output NEW_STAGE
```

* `COMPLETE` contains the 16,450-row junction stage and its matching `river-ids.tsv`.
* `OUTLETS` contains the four geometry and ID files produced by the [marine](outlet-repairs.md) and [ordinary lake](lake-outlet-repairs.md) audits.
* `CASPIAN` contains `caspian.tsv`, `caspian-ids.tsv`, `caspian-objects.tsv` and `kura-replacement.tsv`.
* `BASE/research-objects.tsv` is the original headered catalogue. This release starts with Lop Nur, Kameni and Ravenna. The optional `--tail-objects` input is a separate curated table with the same header. For the complete release it supplies the independent Bodélé palaeolake record after the new river records. Omitting the table leaves only the baseline and Caspian objects.

The script replaces the Kura path at one-based row 6,352 and inserts the first Volga fork coordinate in the nearest segment of row 909. A local longitude correction accounts for latitude. The branch coordinate must fall within 0.2 m of the projected location. The inserted negative scale uses the truncated interpolation of adjacent absolute widths. It does not add a reach or alter the row ID.

Append order is 85 marine contacts, 37 lake contacts and four Caspian reaches. The first Caspian line shares the Volga ID. Terek, Samur and Sulak receive the three new object rows. The generator checks ordering, row counts, scale counts and duplicate research identifiers. Outputs use UTF-8 with LF endings. The network is headerless and the ID and research tables each have one header line.

The full build contains 16,576 network rows, 16,576 matching IDs and seven research objects. A clean rebuild matched all three staging files byte for byte. This verifies assembly only. The source audits describe the geographical limitations.
The optional [three-arm review](junction-repairs.md#rechecking-the-unresolved-approaches) runs after this baseline assembly and keeps the row count and IDs unchanged. Use it to reproduce the later HarbourAtlas2 geometry.
