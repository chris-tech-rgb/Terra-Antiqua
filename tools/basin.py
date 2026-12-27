"""Optional Copernicus GLO-90 patch for the eastern Mediterranean."""
import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import time
import numpy as np
import requests
import rasterio
from rasterio.warp import reproject, Resampling
from rasterio.transform import from_bounds

def fetch(pair):
    x,y = pair
    stem = f'Copernicus_DSM_COG_30_N{y:02}_00_E{x:03}_00_DEM'
    url=f'https://copernicus-dem-90m.s3.amazonaws.com/{stem}/{stem}.tif'
    path = args.cache/(stem + '.tif')
    dst = args.output/f'{x}_{y}.i16'
    if dst.exists() and dst.stat().st_size==2880000: return
    if not path.exists():
        for attempt in range(4):
            try:
                r=requests.get(url,timeout=(20,45))
                if r.status_code==404: return
                r.raise_for_status()
                assert len(r.content)>500
                path.write_bytes(r.content)
                break
            except (requests.RequestException,AssertionError):
                if attempt==3:
                    print('Unavailable',stem,flush=True)
                    return
                time.sleep(2)
    with rasterio.open(path) as dataset:
        assert abs(dataset.bounds.left-x)<.002 and abs(dataset.bounds.top-y-1)<.002
        z=np.zeros((1200,1200),np.float32)
        reproject(rasterio.band(dataset,1),z,dst_transform=from_bounds(x,y,x+1,y+1,1200,1200),
                  dst_crs='EPSG:4326',resampling=Resampling.bilinear)
    # Distinguish original water-flat candidates from near-zero dry land.
    values=np.rint(z*5).clip(-32766,32766).astype('<i2')
    values[(values==0)&(z!=0)]=1
    values.tofile(dst)
    print(x,y,flush=True)

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--cache',type=Path,required=True)
    p.add_argument('--output',type=Path,required=True)
    args=p.parse_args()
    args.output.mkdir(parents=True,exist_ok=True)
    args.cache.mkdir(parents=True,exist_ok=True)
    cells=[(x,y) for x in range(18,38) for y in range(30,43)]
    cells.sort(key=lambda xy:min((xy[0]-a)**2+(xy[1]-b)**2 for a,b in [(25,36),(33,34),(23,35),(29,36)]))
    with ThreadPoolExecutor(7) as pool: list(pool.map(fetch,cells))
