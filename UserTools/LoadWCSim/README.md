# LoadWCSim

LoadWCSim reads a WCSim output file and fills the `ANNIEEvent` store with the MC truth (`MCParticles`, `TrackId_to_MCParticleIndex`, ...) and the PMT hits (`MCHits`). LoadWCSimLAPPD does the same for the LAPPD hits (`MCLAPPDHits`).

So far this README only describes the parent information: which particle produced each photon, and which particle produced each particle.

## Parent information

Samples generated with WCSim from ANNIEsoft/WCSim PR #23 on store Geant4 track IDs:

* for each detected photon, its primary parent and its direct parent (the particle that emitted it);
* for each saved track, its direct parent. As in Geant4, a primary track has parent ID 0.

From ANNIEsoft/WCSim PR #27 on, WCSim also saves every track that is the direct parent of a detected photon, together with all of its ancestors (macro command `/WCSimIO/SaveTracksOnDemand`, on by default).

LoadWCSim turns these track IDs into indices in the `MCParticles` vector once, while it reads the file. Later tools follow the parents by index. They need neither track IDs nor the WCSim file.

### Hits: `MCHit` (LoadWCSim) and `MCLAPPDHit` (LoadWCSimLAPPD)

| Member | Content |
|---|---|
| `Parents` | MCParticles index of the primary parent of each photon. Photons whose primary parent is not in `MCParticles` (dark noise) are left out. |
| `DirectParents` | One entry per photon: the MCParticles index of its direct parent, or one of the codes below. |
| `IsDarknoise` | `MCHit`: true if every photon of the hit is dark noise (primary parent -1). Not filled for `MCLAPPDHit` yet (always false). |

| Code in `DirectParents` | Meaning |
|---|---|
| -1 | dark-noise photon |
| -2 | WCSim did not save the direct parent track (samples generated without WCSim PR #27) |
| -3 | the sample has no direct-parent IDs (generated before WCSim PR #23). `MCLAPPDHit` leaves `DirectParents` empty for such files instead. |

### Particles: `MCParticle`

| Member | Content |
|---|---|
| `DirectParentID` | WCSim track ID of the direct parent: 0 for a primary, -1 if unknown (sample generated before WCSim PR #23, or not given to the constructor). Same convention as `ParticleID`, which is the particle's own track ID. |
| `ParentIndex` | MCParticles index of the direct parent, or one of the codes below (`MCParticle::ParentIndexCode`). |

| `ParentIndexCode` | Value | Meaning |
|---|---|---|
| `kPrimary` | -1 | primary particle (`DirectParentID` 0): it has no parent |
| `kParentNotSaved` | -2 | WCSim did not save the parent track |
| `kParentUnknown` | -3 | no parent information: sample generated before WCSim PR #23, or not set |

**-1 means different things on hits and particles.** A photon always has a parent unless it is dark noise, so on a hit -1 is dark noise. A particle has no parent when it is a primary, so on a particle -1 is `kPrimary`. -2 and -3 mean the same on both.

### Following the parents

`MCParticle` has three member functions. Each is given the `MCParticles` vector that holds the particle, as LoadWCSim filled it.

| Function | Returns |
|---|---|
| `GetAncestors(particles, status)` | indices of the particle's ancestors, nearest first, not including the particle itself; `status` says how the walk ended |
| `GetNeutronAncestor(particles)` | index of the nearest neutron among the ancestors, -1 if there is none |
| `GetNeutronAncestry(particles)` | where the neutron came from: the particle itself if it is a neutron, otherwise its nearest neutron ancestor |

| `MCParticle::LineageStatus` | Value | Meaning |
|---|---|---|
| `Loop` | -1 | the parents form a loop (corrupt input) |
| `Stopped` | 0 | reached a parent that is not saved or unknown: the lineage is incomplete |
| `ReachedPrimary` | 1 | reached a primary: the lineage is complete |

| `MCParticle::NeutronAncestry` | Value | Meaning |
|---|---|---|
| `NoNeutron` | -5 | neither the particle nor an ancestor is a neutron |
| `Primary` | 1 | the neutron is a primary (from the source or the neutrino interaction) |
| `FromProton` | 2 | the neutron was made by a proton |
| `FromNeutron` | 3 | the neutron was made by another neutron |
| `FromOther` | 4 | the neutron was made by another particle, or its parent is not saved or unknown |

Example: for every photon of every PMT hit, the particle that emitted it, its lineage, and its neutron ancestry.

```cpp
std::vector<MCParticle>* particles = nullptr;
std::map<unsigned long, std::vector<MCHit>>* mchits = nullptr;
m_data->Stores["ANNIEEvent"]->Get("MCParticles", particles);
m_data->Stores["ANNIEEvent"]->Get("MCHits", mchits);
for (auto& pmt : *mchits) {
  for (MCHit& hit : pmt.second) {
    for (int p : *hit.GetDirectParents()) {
      if (p < 0) continue;  // dark noise, track not saved, or unknown
      const MCParticle& emitter = particles->at(p);
      MCParticle::LineageStatus status;
      std::vector<int> ancestors = emitter.GetAncestors(*particles, status);
      MCParticle::NeutronAncestry from = emitter.GetNeutronAncestry(*particles);
    }
  }
}
```

### Older files

* Samples generated before WCSim PR #23: no parent IDs in the file. `DirectParents` is -3 (`MCHit`) or empty (`MCLAPPDHit`); `DirectParentID` is -1 and `ParentIndex` is `kParentUnknown`, so every lineage is `Stopped` and a neutron is `FromOther`. `Parents` and `MCHit::IsDarknoise` work as before.
* Samples generated with WCSim PR #23 but without PR #27: some parent tracks are not saved. Those entries are -2 / `kParentNotSaved`, and a lineage stops at the first one.

`MCHit`, `MCLAPPDHit` and `MCParticle` are serialised with class version 1. Files written before (version 0) still load; the new members then keep their default values.
