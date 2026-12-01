# NCQE_XS_MC

MC toolchain for the ANNIE neutral-current quasielastic (NCQE) cross-section analysis. It is the MC counterpart of
`configfiles/NCQE_XS_Data`. It reads a WCSim file and its GENIE (`gntp.*.ghep.root`) file and writes the PhaseII
ntuple (`PhaseIITreeMaker`) with:
- reconstructed tank and MRD clusters;
- MC truth;
- GENIE cross-section and BNB flux weights.

The data and MC toolchains use the same cluster threshold: `ClusterFinder` `MinHitsPerCluster 10`.

## Running

`LoadWCSimConfig` `InputFile` names the WCSim file. `LoadReweightGenieEvent` takes the GENIE file name from the WCSim
file header (`FilePattern LoadWCSimTool`) and looks for it in `FileDir` (`.`), so put the GENIE file in the run
directory.

`ReweightFlux` reads 20 flux histogram files from `UserTools/ReweightFlux/beamData/`. They are not in git; copy the
`beamData/` directory into a fresh clone (the production copy has a 21st file,
`BNBExternalData_uBooNE_KPlus_withoutSciBooNE.root`, which this configuration does not use).

```
./Analyse configfiles/NCQE_XS_MC/ToolChainConfig
```

On the grid, the per-job configuration script typically rewrites `LoadWCSimConfig` and `PhaseIITreeMakerConfig`. In
that case it must also write the `ExtraXSecWeights` line (below), or the NC weight branches are not written.

## Tools

`LoadGeometry`, `LoadWCSim`, `LoadReweightGenieEvent`, `ReweightFlux`, `PMTWaveformSim`, `PhaseIIADCHitFinder`,
`MCParticleProperties`, `CCMCRecoEventLoader`, `TimeClustering`, `FindMrdTracks`, `ClusterFinder`,
`ClusterClassifiers`, `EventSelector`, `AssignBunchTimingMC`, `VertexLeastSquares`, `PhaseIITreeMaker`.

- `PMTWaveformSim` uses this toolchain's copy of `PMTWaveformLognormFit.csv`.
- `CCMCRecoEventLoader` fills the MC truth in the RecoEvent store. It is used here because it handles events without
  a charged lepton: the primary lepton can be the outgoing neutrino.
- `TimeClustering` sets `DropDeadHitsBeforeClustering 0` explicitly. This is also the tool's default.

## NCQE-specific output

### Followers: every gamma

`CCMCRecoEventLoader` is set with `FollowerCheck 1` and `FollowerSelection AllGamma`, so every MC gamma is written
to the `trueFollower*` branches, primaries included:
- primary de-excitation gammas are the entries with `trueFollowerParentPDG == 0`;
- `trueFollowerX/Y/Z` are the start direction (unit vector), not a position.

The default, `FollowerSelection CC`, is the CC selection: non-primary e±, μ±, and gammas from π⁰ decays.

### GENIE truth (trigger tree)

| Branch | Content |
|---|---|
| `trueTargetNucleonPDG` | Struck nucleon PDG: 2212, 2112, or a GENIE di-nucleon code (2000000200/201/202) for MEC. 0 when there is no struck nucleon. |
| `trueTargetNucleonEnergy` | Struck nucleon energy. In MeV: about 900 to 940 for bound nucleons. |
| `trueRemnantNucleusPDG` | Remnant nucleus PDG from GENIE's record. −1 when GENIE defines none, which is most events. |

The nucleons leaving the nucleus (after final-state interactions) are in `truePrimaryPdgs` with the parallel
`trueFSP*` arrays. GENIE's final-state counts are in `trueProtons` and `trueNeutrons`.

`DirtMu` is 1 and `weight_DirtUnc` is empty: both come from `CCMCCorrection`, which this toolchain does not run.
Earlier builds of this branch wrote uninitialised memory to `DirtMu`.

### GENIE reweighting

`LoadReweightGenieEventConfig` holds the reweighting of the NCQE analysis:
- `All0`: a 100-universe multisim over 44 knobs with MicroBooNE-tune σ;
- single-dial variations, listed below;
- the tuned central value.

The single-dial variations are written through `PhaseIITreeMaker` `ExtraXSecWeights` as `weight_<name>_UBGenie`:

| Branch | Dial | Variation (universe 0 / 1) |
|---|---|---|
| `weight_NormNCMEC_UBGenie` | NC MEC normalisation | minmax, dial +2 / −2 (×2 / ×0) |
| `weight_MaNCEL_UBGenie` | NC elastic axial mass | +1σ / −1σ |
| `weight_EtaNCEL_UBGenie` | NC elastic strange axial form factor | +1σ / −1σ |
| `weight_MaCCQE_UBGenie` | CCQE axial mass | minmax at tuned CV ± 3.467735 (uB tune σ) |
| `weight_CoulombCCQE_UBGenie` | CCQE Coulomb correction | minmax ±1.5 |
| `weight_RPA_CCQE_UBGenie`, `weight_AxFFCCQEshape_UBGenie`, `weight_VecFFCCQEshape_UBGenie` | as named | MicroBooNE settings |
| `weight_All0_UBGenie` | 44 knobs | multisim, 100 universes |
| `weight_TunedCentralValue_UBGenie` | MicroBooNE tune | central value |

The comments in `LoadReweightGenieEventConfig` give the dial conventions of each mode.

## Relation to the NCQE MC production

The NCQE MC production used toolchain `NCQE_XS_reco` on the branch `LatestMC_NC_with_CCdev` of
`S81D/ToolAnalysis`, tagged `ncqe-mc-production-2026-10`. This toolchain is that configuration ported to Application,
with these differences:
- **Reweight branch names.** The single-dial variations ran under existing CC calculator names in production. Their
  calculators are the same (same dials, modes and seeds, and each has its own random engine), so their weights are
  expected to be identical.

  | Here | In production |
  |---|---|
  | `NormNCMEC` | `XSecShape_CCMEC` |
  | `MaNCEL` | `DecayAngMEC` |
  | `EtaNCEL` | `Theta_Delta2Npi` |
  | `MaCCQE` | `NormCCCOH` |
  | `CoulombCCQE` | `ThetaDelta2NRad` |

- **`trueFollowerStopT`** holds the follower stop times. In production it repeated `trueFollowerStartT`.
- **Truth loader.** `CCMCRecoEventLoader` replaces the production `MCRecoEventLoader`, which was the same code before
  the CC tool was split off. It skips target-flagged particles (`GetFlag() != 0`) when filling `truePrimaryPdgs` /
  `trueFSP*`, so target nuclei no longer appear there.
- **Failed vertex fits** have `recoLeastSqVtx*` = −9999 (and `recoLeastSqEr*` = −9999). In production they were
  (−99, −98.8554, −100.681) m, the `VertexLeastSquares` failure value shifted by the tank centre. Both fail a
  "vertex found" cut such as `recoLeastSqVtxX >= −50`.
- **Reconstruction** uses the tools and input files on Application, which changed after the production. On the same
  input (run 100, 1393 events), truth and weights match the production ntuple as above; tank hits and clusters do not
  (every event with tank hits differs; 887 tank clusters instead of 893; MRD unchanged). Causes:
  - PMT status (#357, #364): channel 358 off, 366 on; new WCSim dead-PMT list.
  - Barrel PMTs 453/455: y positions swapped back (#387).
  - `PhaseIIADCHitFinder` `Fixed_2023_Gains` (#391): hit-time threshold relative to the pulse baseline, not the ADC
    threshold (median Δt −0.4 ns).
  - `PMTWaveformSim` draws all channels from one `TRandom3`, so a change in which channels fire changes later charges.
  - Not tested separately: `LoadWCSim` (#372 and later), `TankPMTTimingOffsets.csv` (#375), `LoadGeometry`,
    `TimeClustering`, `VertexLeastSquares` (#361).

  The tag `ncqe-mc-production-2026-10` reproduces the production ntuples, except for the items below.
- **Weight maps.** Application also writes all weights a second time, in the map branches `XSecWeights` and
  `FluxWeights` (production had no dictionary for them): 10.3 of 21.6 MB in run 100 (production file: 11.3 MB).
  Use the `weight_*` branches. The NCQE and CC analysis code (`xsec_analyzer` preps, NCQE notebooks) reads only
  those; no known code reads the maps (checked 2026-12-01).
- **Not reproducible run to run** (any version): `bunchTimes` (clock-seeded); `weight_All0_UBGenie` in ~1 % of events
  (DIS; 1 to 100 universes, relative 2e-5 to 6e-3; cause unknown); `recoLeastSq*` (mostly < 1 mm; ~3 % of fits move
  by up to 0.4 m, and a few fail in only one run).
