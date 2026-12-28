# Application emblem

The toolbar and the Windows icon use the same orthographic view centred at 18 degrees east and 18 degrees north. The mark uses a navy ocean, teal land, gilt shore strokes and a fine circular rim. The second rim and graticule appear only where the display size can support them. The design does not represent a dated coastline or a data layer.

## Desktop build

Run the normal `build.cmd`. The native generator in `tools/make_icon.cpp` writes a transparent 32-bit icon to `build/TerraAntiqua.ico`. The resource compiler embeds it as icon group 101. Windows gets native sizes of 16, 20, 24, 28, 32, 40, 44, 48, 56, 64, 72, 80, 96, 128 and 256 pixels. There is no separate icon to install. The window uses the system icon metrics for its current DPI and updates the two handles when moving between monitors. The Direct2D toolbar rasterizes at its own physical size.

The `--verify-hints` exercise reads back the large and small window icons at several DPI inputs. The icon group can also be checked independently with Windows resource extraction. Windows may cache an earlier shell image, and shortcuts with a custom icon can override the executable.

## Optional artwork regeneration

The coastline source is [Natural Earth 1:10m land](https://www.naturalearthdata.com/downloads/10m-physical-vectors/10m-land/), [public domain](https://www.naturalearthdata.com/about/terms-of-use/). The Windows build uses only the projected drawing commands in `src/emblem_paths.h`. It does not download shapefiles, need Python or read the map-data directory to display the emblem.

To rebuild the drawing commands, use Python with NumPy, PyShp and Shapely 2. The second command writes the full-resolution SVG in an output directory. PNG sizes are optional and require resvg-py. Omit them for SVG only. Large print sizes need more memory.

```powershell
python tools/project_emblem.py ne_10m_land.zip
python tools/emblem_master.py ne_10m_land.zip build/mark 4096 8192 16384
```

The master preserves the full projected coastline paths. The projection includes three levels of detail. Windows frames smaller than 36 pixels use the 36-pixel toolbar design, including its coast geometry, relative rim width, stroke weights and land tint. The renderer samples each frame directly. Larger frames follow the toolbar at that same physical size. Supersampling and a minimum stroke width keep small sizes readable. A high-resolution print does not add geographic accuracy beyond the source scale.
