# Greenland ice-surface changes

[Lauritzen et al. (2025)](https://doi.org/10.5194/tc-19-3599-2025) constrain ice sheet evolution with ice-core elevation histories. [Their archive](https://doi.org/10.5281/zenodo.15681862) provides the model outputs under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Terra Antiqua selects run 366, differences, masks, reprojects and quantises the data. The rendered result is a derived scenario. It does not reproduce an observation of a particular fjord or imply agreement between ensemble members.

## Build

The example assumes the Python environment and cache from the main [build instructions](../README.md). The range reader uses parts of the exact 43,319,242,723-byte `Snapshots.zip` rather than requiring storage of the whole archive. It verifies the member header, compressed stream end, output length and ZIP CRC. Allow about 1.6 GB of additional scratch space. Alternatively supply an extracted `ex_366_highres.nc` directly as the input to `greenland.py`.

```powershell
..\TerraEnv\Scripts\python.exe tools\ice_ranges.py ..\TerraCache\member
..\TerraEnv\Scripts\python.exe tools\greenland.py ..\TerraCache\member\ice.nc ..\TerraDesktop\Data\ice ..\TerraCache\ne_10m_land.zip
```

## Time, footprint and height

The source has 400 output intervals, each 50 years long, on a 10 km EPSG:3413 grid. The source model ends in 2000 CE and uses 365-day years. For the state variables `usurf` and `thk`, use the **end** of `time_bounds`, consistent with the [PISM output convention](https://github.com/pism/pism/blob/v2.1/doc/sphinx/manual/practical-usage/saving-diagnostics.rst). The centre of the interval is 25 years earlier. The 31 selected frame endpoints are 3000 through 1500 years before the model endpoint. The first precedes the first atlas year by one calendar year under no-year-zero numbering. Selecting the nearest frame never assigns its change to the selected calendar year.

The source surface change is `usurf(t) − usurf(2000 CE)`. This difference includes both bed and ice effects in the experiment. A nonzero difference requires ice thickness above zero and a grounded fraction of at least 0.999 at both endpoints, with effectively full support after resampling. Restrict the projected area to Greenland's main landmass using the pinned Natural Earth polygon to avoid Canadian Arctic cells in the same computational domain. Display over modern land only. No separate relative sea-level correction is added to the ice.

The derived grid is 650 by 250 at 0.1° spacing, from 75° W to 10° W and 59° N to 84° N. The files are little-endian signed 16-bit decimetres in northwest-first order. Zero can indicate a masked area or no resolved change. The model grid remains much coarser than most output cells. Linear spatial sampling can soften the boundary. Where the grounded-ice condition fails, the reference returns and the edge can be abrupt. Ice extent, floating ice, calving fronts and ancient shorelines are outside the reconstruction.

At 80.35° N, 21.65° W the first and last encoded differences are +710.6 m and −48.5 m. These add to the same modern ETOPO display cell. The change between the two frames is 759.1 m at that sample. This figure tests grid indexing and units. It is not a surveyed amount of ice loss.
