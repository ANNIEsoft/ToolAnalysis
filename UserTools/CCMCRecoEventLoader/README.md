# CCMCRecoEventLoader

Loads MC truth into the `RecoEvent` store for `PhaseIITreeMaker`. A copy of `MCRecoEventLoader` with these differences:
the primary lepton can be e, μ, ν_e or ν_μ (so NC events are handled), target-flagged particles (`GetFlag() != 0`)
are skipped, and it can store follower particles.

## Data

Sets in `RecoEvent`:
* `PdgPrimary`, `TrueVertex`, `TrueStopVertex`, `TrueMuonEnergy`, `TrueTrackLengthInWater`, `TrueTrackLengthInMRD`,
  `ProjectedMRDHit`: the primary lepton
* `MCPi0Count`, `MCPiPlusCount`, `MCPiMinusCount`, `MCK0Count`, `MCKPlusCount`, `MCKMinusCount`, `NRings`,
  `IndexParticlesRing`: as in `MCRecoEventLoader`
* `PrimaryPdgs`, `FSPEnergies`, `FSPStartT`, `FSPStopT`, `FSPDirX/Y/Z`, `FSPTankTrackLengths`, `FSPMrdTrackLengths`,
  `FSPContained`, `FSPMrdAngles`: one entry per primary particle
* `NeutronCount`, `PositronCount`, `GammaCount`: primary neutrons, and primary e⁺ and γ below 100 MeV
* With `FollowerCheck 1`: `FollowerE`, `FollowerPDG`, `FollowerParentPDG`, `FollowerStartT`, `FollowerStopT`,
  `FollowerDirX/Y/Z`

## Configuration

```
verbosity 0
GetPionKaonInfo 1
GetNRings 1
ParticleID 13
FollowerCheck 0
FollowerSelection CC
xshift 0.
yshift 14.46469
zshift -168.1
```
(defaults shown)
* `GetPionKaonInfo`, `GetNRings`: as in `MCRecoEventLoader`. `ParticleID` is read but not used.
* `FollowerSelection` (with `FollowerCheck 1`): `CC`, non-primary e±, μ± and γ from π⁰ decays; `AllGamma`, every γ,
  primaries included (their `FollowerParentPDG` is 0). Other values fail `Initialise`.
* `yshift`, `zshift`: added to the true lepton start and stop positions (cm). `xshift` is read but not used.
