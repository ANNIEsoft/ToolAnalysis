# ReweightFlux

ReweightFlux
To be ran following LoadReweightGenieEvent Tool in ToolChain

## Data

**flux_weights** `map<string, vector<double>>` (ANNIEEvent)
* Beam flux weight systematics: one entry per calculator, keyed `<name>_<type>` (e.g. `horncurrent_FluxUnisim`), one weight per universe.

## Configuration

Full example: `configfiles/NCQE_XS_MC/ReweightFluxConfig`.

```
weight_functions_flux piplus,horncurrent
horncurrent type:FluxUnisim|CentralValue_hist_file:"beamData/UnisimHists/july24_baseline_flux.root"|...|mode:multisim|number_of_multisims:100
```

## Input files

Histogram paths are relative to `$FW_SEARCH_PATH` (`UserTools/ReweightFlux`, set in `Setup.sh`). The `beamData/` files (20 in `configfiles/NCQE_XS_MC/ReweightFluxConfig`) are not in git; copy them into a fresh clone. A missing file stops the run with `<Calc>: cannot open flux input file <path>`.
