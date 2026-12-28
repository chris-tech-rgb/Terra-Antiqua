"""Join HydroLAKES v1.0 DBF attributes to exact, unmerged directory IDs."""
import argparse
import csv
import pathlib
import struct
import zipfile


def attributes(archive):
    # Read DBF metadata instead of assuming a fixed byte offset or record order.
    with zipfile.ZipFile(archive) as z:
        [member] = [p for p in z.namelist() if p.lower().endswith("/hydrolakes_polys_v10.dbf")]
        with z.open(member) as f:
            n, start, size = struct.unpack_from("<IHH", f.read(32), 4)
            fields, offset = {}, 1
            header = f.read(start - 32)
            for i in range(0, len(header) - 31, 32):
                name = header[i:i+11].rstrip(b"\0").decode("ascii")
                width = header[i+16]
                fields[name] = slice(offset, offset + width)
                offset += width
            if offset != size or n < 1:
                raise ValueError("Unexpected DBF record layout")
            hid = fields["Hylak_id"]
            for _ in range(n):
                row = f.read(size)
                if len(row) != size:
                    raise ValueError("Truncated HydroLAKES DBF")
                if row[0] == 32:
                    yield int(row[hid]), row, fields


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("objects", type=pathlib.Path)
    parser.add_argument("archive", type=pathlib.Path)
    parser.add_argument("output", type=pathlib.Path)
    args = parser.parse_args()
    with args.objects.open(encoding="utf-8-sig") as f:
        wanted = {int(r["id"][6:]): r for r in csv.DictReader(f, delimiter="\t")
                  if r["category"] == "2" and r["source"] == "HL" and r["id"].startswith("hydro-")}
    facts = {}
    for hid, raw, fields in attributes(args.archive):
        if hid not in wanted:
            continue
        r = wanted[hid]
        area = float(raw[fields["Lake_area"]])
        elevation = int(raw[fields["Elevation"]])
        kind = int(raw[fields["Lake_type"]])
        if hid in facts or area <= 0 or kind not in (1, 2, 3) or not (-500 < elevation < 9000 or elevation == -9999):
            raise ValueError(f"Check lake key {hid} against the v1.0 source and the reservoir filter")
        facts[hid] = (r["id"], r["lon"], r["lat"], area, "" if elevation == -9999 else elevation, kind)
    if facts.keys() != wanted.keys() or not facts:
        raise ValueError("No complete join. Check the lake edition")
    with args.output.open("x", encoding="utf-8", newline="") as f:
        writer = csv.writer(f, delimiter="\t", lineterminator="\n")
        writer.writerow(["id", "lon", "lat", "area_km2", "elevation_m", "lake_type"])
        writer.writerows(facts[k] for k in sorted(facts))
    print(len(facts), "direct lake joins")


if __name__ == "__main__":
    main()
