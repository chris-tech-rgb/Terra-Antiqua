# The Nile before impoundment

Carolin Johansson (Uppsala University, 2014), [SND 0944](https://doi.org/10.57804/8zx7-dg82), digitised regional 1:25,000 surveys around the Second Cataract in northern Sudan. The [report](https://www.diva-portal.org/smash/get/diva2%3A716261/FULLTEXT02.pdf), figure 11, identifies the river course as 1955. Open access does not establish permission to republish the archive. The repository supplies the conversion and references only.

## Reproduction

With the dependencies listed in the main build instructions, run this from the checkout root.

```powershell
python tools/nubia.py --cache ../TerraCache/nubia --output ../TerraDesktop/Data/nubia
```

The builder verifies the SHA-256 of the 3,111,786-byte original vector archive. It reads the corrected height field from shorelines, contours, spot heights on both banks and river polygons. These values already include the source correction. The conversion discards empty shapes and invalid coordinate sentinels, checks Egypt Red Belt (EPSG:22992), and transforms to WGS 84. The site inventory is unused.

The grid spans 31.14–31.54° E and 21.71–22.26° N. Its 1,440 columns and 1,980 rows run eastward and southward from the northwest corner. Cell spacing of one arcsecond controls rendering density. The original map, control points and interpolation determine the usable detail.

- Rasterised constraints are thinned to one representative per two-by-two block before linear triangulation. The land surface is smoothed over neighbouring cells. Where it lacks nearby constraints or approaches the edge of the surveyed area, the viewer blends towards surrounding relief.
- The river polygons supply banks and holes for islands. Two corrected water heights, 117 and 127 m, are softened across their join. A signed distance field places the shoreline between sampled cells.
- `survey.i16` holds four interleaved little-endian signed 16-bit components. The first two represent terrain and river level in decimetres. The third is signed distance in hundredths of a cell, clipped to 20 cells. The fourth is the terrain blending weight multiplied by 32,767. This is a graphical transition, without a statistical interpretation.

## Interpretation

Today much of this valley is covered by a reservoir. Removing its water polygon alone would leave the elevated flat surface of the reservoir in the elevation model. The surveyed terrain and river replace that geometry inside their supported area. This is a shared approximation across the entire time window. The twentieth-century banks do not establish the location of earlier bars, flood levels or the ancient channel bed. The camera target at 31.30625° E, 21.91264° N intersects the lower survey stage. The numerical control can still show the much higher recent surface.
