"""Prepare the extended Etna surface and water grid. See docs/imagery.md."""

import math
from argparse import ArgumentParser
from pathlib import Path

import numpy as np
import rasterio
from bootstrap import download
from rasterio.enums import Resampling

BOUNDS = (14.25, 37.2, 15.45, 38.4)
# Source sizes and SHA-256 digests for Copernicus GLO-30 and WorldCover v200.
DEM = {
    (37, 14): (
        43328063,
        "ef031472f130b02aa46a2f3a93b6295e2700e13fc395d36c3234b340bb90215c",
    ),
    (37, 15): (
        11547146,
        "76bd0a0140382980d3ec0cdff7187cea3f597f00d875abb62d6c8f1b41000095",
    ),
    (38, 14): (
        4262301,
        "699ac20325063129a47dffb6829b6b9317f1678824c0ef6e36a01b9f96fdbc42",
    ),
    (38, 15): (
        12625449,
        "7994668a7b16f6c7994d1325eaf0481a1d44d18a50c9ecd8163d5e3cf1130370",
    ),
}
COVER = {
    12: (39179639, "868a73947679644d10a522dc5e177fcaa5d5b35f7785179180020678e3f7e801"),
    15: (17900043, "fb9838d3687891252dd941ac14af7118a1f09eb5b5e64dabf8a379fc8c78a803"),
}


def etna_surface(cache, output):
    """Produce the extended Etna DSM and class flags in desktop byte order."""
    from rasterio.transform import from_bounds
    from rasterio.warp import reproject
    from rasterio.windows import Window

    west, south, east, north = bounds = BOUNDS
    step = 3600
    cols, rows = round((east - west) * step), round((north - south) * step)
    # The AWS DSM COGs contain pixel-centred postings, with duplicate
    # postings removed on south and east edges. Stitch before resampling.
    grid = np.full((rows + 1, cols + 1), np.nan, np.float32)
    for x in range(math.floor(west), math.ceil(east)):
        for y in range(math.floor(south), math.ceil(north)):
            stem = f"Copernicus_DSM_COG_10_N{y:02}_00_E{x:03}_00_DEM"
            file = cache / (stem + ".tif")
            url = f"https://copernicus-dem-30m.s3.amazonaws.com/{stem}/{file.name}"
            download(cache, (file.name, url, *DEM[y, x]))
            with rasterio.open(file) as d:
                assert d.shape == (step, step) and d.crs.to_epsg() == 4326
                assert np.allclose(d.xy(0, 0), (x, y + 1), atol=1e-8, rtol=0)
                i = round((x - west) * step)
                j = round((north - y - 1) * step)
                x0, x1 = max(0, i), min(cols + 1, i + step)
                y0, y1 = max(0, j), min(rows + 1, j + step)
                win = Window(x0 - i, y0 - j, x1 - x0, y1 - y0)
                grid[y0:y1, x0:x1] = d.read(1, window=win)
    assert np.isfinite(grid).all()
    z = 0.25 * (grid[:-1, :-1] + grid[:-1, 1:] + grid[1:, :-1] + grid[1:, 1:])
    assert z.max() < 4000 and z.max() > 3000 and z.min() > -300
    # A signed short counts fifths of a metre. Keep the raw surface,
    # including modern buildings. The water flag controls water rendering.
    raw = np.rint(z * 5).astype("<i2")
    del grid, z
    flags = np.zeros((rows, cols, 4), np.uint8)
    for x in [12, 15]:
        mapfile = cache / f"ESA_WorldCover_10m_2021_v200_N36E{x:03}_Map.tif"
        url = (
            "https://esa-worldcover.s3.eu-central-1.amazonaws.com/v200/2021/map/"
            + mapfile.name
        )
        download(cache, (mapfile.name, url, *COVER[x]))
        box = (max(west, x), south, min(east, x + 3), north)
        x0, x1 = round((box[0] - west) * step), round((box[2] - west) * step)
        with rasterio.open(mapfile) as d:
            assert d.crs.to_epsg() == 4326 and d.count == 1
            win = d.window(*box).round_offsets().round_lengths()
            assert np.allclose(d.window_bounds(win), box, rtol=0, atol=1e-7)
            lc = d.read(1, window=win)
            assert not np.any(lc == 0)
            fraction = np.empty((rows, x1 - x0), np.float32)
            reproject(
                (lc == 80).astype(np.uint8),
                fraction,
                src_transform=d.window_transform(win),
                src_crs=d.crs,
                dst_transform=from_bounds(*box, x1 - x0, rows),
                dst_crs=d.crs,
                resampling=Resampling.average,
            )
            flags[:, x0:x1, 0] = fraction >= 0.5
            del lc, fraction
    # Sanity checks at Etna and in open water on each coast.
    for lon, lat, wet in [(15, 37.75, 0), (15.4, 37.58, 1), (14.8, 38.22, 1)]:
        i, j = round((lon - west) * step), round((north - lat) * step)
        assert flags[j, i, 0] == wet
        if wet:
            assert abs(raw[j, i]) < 5
        else:
            assert raw[j, i] > 10000
    print(
        "Etna surface",
        bounds,
        raw.shape,
        "peak m",
        int(raw.max()) / 5,
        "water cells",
        np.count_nonzero(flags[..., 0]),
        flush=True,
    )
    for file, value in [("etna2.i16", raw), ("etna2.rgba", flags)]:
        tmp = output / (file + ".working")
        value.tofile(tmp)
        assert tmp.stat().st_size == value.nbytes
        tmp.replace(output / file)


if __name__ == "__main__":
    parser = ArgumentParser(description=__doc__)
    parser.add_argument("--cache", type=Path, required=True)
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    if args.cache.resolve() == args.output.resolve():
        parser.error("Choose different cache and output directories")
    if not __debug__:
        parser.error("Disable Python optimization to enable validation")
    args.cache.mkdir(parents=True, exist_ok=True)
    args.output.mkdir(parents=True, exist_ok=True)
    etna_surface(args.cache, args.output)
