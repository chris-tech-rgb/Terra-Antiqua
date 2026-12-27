# Greenland ice-surface changes

[Lauritzen et al. (2025)](https://doi.org/10.5194/tc-19-3599-2025) constrain ice sheet evolution with ice-core elevation histories. [Their archive](https://doi.org/10.5281/zenodo.15681862) provides the model outputs under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Terra Antiqua selects run 366, differences, masks, reprojects and quantises the data. The rendered result is a derived scenario. It does not reproduce an observation of a particular fjord or imply agreement between ensemble members.

## Build

This optional layer is independent of the [climate grids](climate.md) and [vegetation models](vegetation.md). First run the [bootstrap](bootstrap.md) with the paths in the [main instructions](../README.md). It supplies the pinned Natural Earth land archive. The range reader downloads about 508 MB of compressed data for a single member of the 43,319,242,723-byte `Snapshots.zip`. The server must honour HTTP byte ranges. It verifies the member header, compressed stream end, output length and ZIP CRC. Allow about 1.6 GB of additional scratch space. Alternatively supply an extracted `ex_366_highres.nc` directly as the input to `greenland.py`.

```powershell
..\TerraEnv\Scripts\python.exe tools\ice_ranges.py ..\TerraCache\member
..\TerraEnv\Scripts\python.exe tools\greenland.py ..\TerraCache\member\ice.nc ..\TerraDesktop\Data\ice ..\TerraCache\ne_10m_land.zip
```

The output directory must contain all 31 files from `1500.i16` through `3000.i16` in steps of 50. Each file occupies 325,000 bytes. Restart the application after installation. Open the Greenland landscape in **Explore** or move the camera to Greenland. Press **C** outside text entry to swap two ancient dates. At a fixed location, years mapped to the same model output will have the same ice anomaly.

## Time, footprint and height

The source has 400 output intervals, each 50 years long, on a 10 km EPSG:3413 grid. The source model ends in 2000 CE and uses 365-day years. For the state variables `usurf` and `thk`, use the **end** of `time_bounds`, consistent with the [PISM output convention](https://github.com/pism/pism/blob/v2.1/doc/sphinx/manual/practical-usage/saving-diagnostics.rst). The centre of the interval is 25 years earlier. The 31 selected frame endpoints are 3000 through 1500 years before the model endpoint. The first endpoint corresponds to 1001 BCE, one year before the opening boundary of the timeline. The last corresponds to 500 CE. For a positive year number `n`, the model age is `1999 + n` for BCE and `2000 − n` for CE. The viewer selects the nearest 50-year endpoint and resolves ties toward the older one. It applies no temporal blending to ice heights. The sea-level model uses a different origin of 1950 CE.

The source surface change is `usurf(t) − usurf(2000 CE)`. This difference includes both bed and ice effects in the experiment. A nonzero difference requires ice thickness above zero and a grounded fraction of at least 0.999 at both endpoints, with effectively full support after resampling. The converter clips the result to Greenland's main landmass using the pinned Natural Earth polygon. This excludes Canadian Arctic cells within the same computational domain. The renderer applies the anomaly to the active ETOPO surface on land and tapers it close to the shoreline. The ice calculation has no separate sea-level adjustment.

The derived grid is 650 by 250 at 0.1° spacing, from 75° W to 10° W and 59° N to 84° N. The files are little-endian signed 16-bit decimetres in northwest-first order. Zero can indicate a masked area or no resolved change. The model grid remains much coarser than most output cells. Linear spatial sampling can soften the boundary. Where the grounded-ice condition fails, the reference returns and the edge can be abrupt. Ice extent, floating ice, calving fronts and ancient shorelines are outside the reconstruction.

## Reading the result

At 80.35° N, 21.65° W the first and last encoded differences are +710.6 m and −48.5 m. Their 759.1 m difference is a test of grid indexing, units and model timing. With the same relief grid active, the terrain profile uses the same reference height at both dates. The gold trace shows that reference. Zooming enough to activate [finer relief](relief.md) can change the reference height while the ice anomaly stays on its 10 km source grid.

Snow colour in Natural view is a separate visual estimate. Its edge cannot establish a glacier boundary, and a change in surface height alone cannot measure ice loss.
