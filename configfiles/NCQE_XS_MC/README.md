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
- `TimeClustering` sets `DropDeadHitsBeforeClustering 0` explicitly. The tool does not initialise this flag itself.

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
- **Other tools** are taken as they are on Application. Comparing an ntuple from this toolchain with the production
  ntuple on the same input is the test that the output is unchanged.
- **`bunchTimes`** is not reproducible event by event in any version. `AssignBunchTimingMC` seeds its jitter from the
  clock.
