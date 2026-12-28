"""Optional print master. See project_emblem.py for input and projection.

Create an SVG with the full Natural Earth geometry and optional PNGs.
The desktop build does not load these files or require these packages.
"""
import math
from pathlib import Path
import sys
import numpy as np
import shapely as s
from project_emblem import longitude, phi, project, project_land


def curve(coords):
    return 'M' + ' '.join('%.4f,%.4f' % (1000*x, 1000*y) for x, y in coords)


def graticule():
    lines = []
    for is_meridian in (True, False):
        for fixed in range(-180, 180, 30) if is_meridian else range(-60, 90, 30):
            xy = np.empty((1801, 2))
            xy[:, int(not is_meridian)] = longitude+fixed if is_meridian else fixed
            xy[:, int(is_meridian)] = np.linspace(-90 if is_meridian else longitude-180,
                                                  90 if is_meridian else longitude+180, 1801)
            lon, lat = np.radians(xy.T)
            front = np.sin(phi)*np.sin(lat) + np.cos(phi)*np.cos(lat)*np.cos(lon-math.radians(longitude))
            for run in np.split(xy, np.flatnonzero(np.diff(front > 0))+1):
                if len(run) > 1:
                    x, y = np.radians(run[len(run)//2])
                    if np.sin(phi)*np.sin(y) + np.cos(phi)*np.cos(y)*np.cos(x-math.radians(longitude)) > 0:
                        lines.append(curve(project(run)))
    return ''.join(lines)


def artwork(source):
    surface = project_land(source, 0)
    coast = ''.join(curve(ring.coords)+'Z' for poly in s.get_parts(surface)
                    for ring in [poly.exterior, *poly.interiors])
    return f'''<svg xmlns="http://www.w3.org/2000/svg" xmlns:xlink="http://www.w3.org/1999/xlink" width="8192" height="8192" viewBox="-1000 -1000 2000 2000">
<title>Terra Antiqua</title>
<desc>Orthographic Earth facing 18 degrees east, 18 degrees north. Natural Earth 1:10m land. Emblem only.</desc>
<defs>
  <radialGradient id="sea" cx="34%" cy="24%" r="77%">
    <stop stop-color="#13374b"/><stop offset=".62" stop-color="#0a2334"/><stop offset="1" stop-color="#050f1e"/>
  </radialGradient>
  <radialGradient id="land" cx="-320" cy="-520" r="1540" gradientUnits="userSpaceOnUse">
    <stop stop-color="#65a8a0"/><stop offset=".55" stop-color="#478a85"/><stop offset="1" stop-color="#194c52"/>
  </radialGradient>
  <linearGradient id="foil" x1="18%" y1="8%" x2="80%" y2="93%">
    <stop stop-color="#ffe8ad"/><stop offset=".25" stop-color="#e7b873"/>
    <stop offset=".48" stop-color="#f9dca3"/><stop offset=".8" stop-color="#d7a662"/><stop offset="1" stop-color="#aa733b"/>
  </linearGradient>
  <linearGradient id="edge" x1="0" x2="0.76" y1="0.11" y2="1">
    <stop stop-color="#fff0c2"/><stop offset=".47" stop-color="#f6d896"/><stop offset="1" stop-color="#d5a461"/>
  </linearGradient>
  <clipPath id="disc"><circle r="931"/></clipPath>
  <path id="landmass" fill-rule="evenodd" d="{coast}"/>
</defs>
<circle r="1000" fill="url(#foil)"/>
<circle r="976" fill="url(#sea)"/>
<circle r="936" stroke="url(#foil)" stroke-width="8" fill="none"/>
<g clip-path="url(#disc)">
  <use xlink:href="#landmass" fill="url(#land)"/>
  <path fill="none" stroke="#c6ebe1" stroke-opacity=".24" stroke-width="1.85" d="{graticule()}"/>
  <use xlink:href="#landmass" fill="none" stroke="url(#edge)" stroke-width="3.8" stroke-linejoin="round"/>
</g>
</svg>'''


if __name__ == '__main__':
    svg = artwork(Path(sys.argv[1]))
    directory = Path(sys.argv[2])
    directory.mkdir(exist_ok=True, parents=True)
    (directory/'Terra Antiqua.svg').write_text(svg, encoding='ascii')
    for width in map(int, sys.argv[3:]):
        from resvg_py import svg_to_bytes
        data = svg_to_bytes(svg_string=svg, width=width, height=width, skip_system_fonts=True)
        (directory/f'Terra Antiqua {width}.png').write_bytes(data)
        print(width, len(data), flush=True)
