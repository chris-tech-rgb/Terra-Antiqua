"""Optional parallel extractor for the exact 2025 v1 archived PISM member."""

import concurrent.futures
import struct
import sys
import time
import zlib
from pathlib import Path

import requests

directory = Path(sys.argv[1])
directory.mkdir(parents=True, exist_ok=True)
url = "https://zenodo.org/records/15681862/files/Snapshots.zip"


def segment(start, size):
    for attempt in range(5):
        try:
            with requests.get(
                url,
                headers={"Range": f"bytes={start}-{start + size - 1}"},
                stream=True,
                timeout=65,
            ) as r:
                assert (
                    r.status_code == 206
                    and r.headers["Content-Range"]
                    == f"bytes {start}-{start + size - 1}/43319242723"
                )
                b = r.content
                assert len(b) == size
                return b
        except Exception:
            if attempt == 4:
                raise
            time.sleep(attempt + 1)


header = 27204618715
hdr = segment(header, 200)
assert hdr[:4] == b"PK\x03\x04" and b"ex_366_highres.nc" in hdr
a, b = struct.unpack_from("<HH", hdr, 26)
start = header + 30 + a + b
total = 507614789
chunk = 8388608


def fetch(i):
    p = directory / f"portion_{i}.bin"
    n = min(chunk, total - i)
    if not p.exists() or p.stat().st_size != n:
        p.write_bytes(segment(start + i, n))
    return p


with (
    concurrent.futures.ThreadPoolExecutor(6) as pool,
    (directory / "ice.nc").open("wb") as f,
):
    d = zlib.decompressobj(-15)
    crc = 0
    for p in pool.map(fetch, range(0, total, chunk)):
        decoded = d.decompress(p.read_bytes())
        f.write(decoded)
        crc = zlib.crc32(decoded, crc)
        print(f.tell(), flush=True)
    assert d.eof and f.tell() == 1088665276 and crc == 3027380327
