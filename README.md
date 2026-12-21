# Example B4e — Neutron Interaction Simulation

## Overview

B4e is a Geant4 example adapted from the standard **B4a** calorimeter example.
It simulates neutron transport, energy deposition, and range measurement
through an **Iron target slab** followed by a large **Borated Polyethylene detector**.

The layered calorimeter of B4a has been replaced by a compact, single-block
rectangular geometry suited for neutron physics studies across the full energy range.

---

## Geometry

```
 World (Galactic vacuum)
 ├─ IronTarget       [G4_Fe]             5 cm (Z) × 50 cm × 50 cm
 └─ BPolyDetector    [BoratedPoly]     200 cm (Z) × 50 cm × 50 cm
```

- **IronTarget**: 5 cm iron slab — induces nuclear interactions, produces secondaries.
- **BPolyDetector**: 200 cm borated polyethylene block — contains and detects neutrons and
  charged secondaries. 200 cm depth ensures full containment of 100 MeV neutrons.
- **Borated Polyethylene composition**: 83.4% C, 11.6% H, 5.0% B (by mass), ρ = 1.01 g/cm³.

---

## Primary Beam

- **Particle**: Neutron
- **Energy**: 100 MeV
- **Direction**: (0, 0, +1)

---

## Physics Lists

Three options are provided in `exampleB4e.cc`. Uncomment **one** at a time:

| Option | Physics List     | Best for                                             |
|--------|-----------------|------------------------------------------------------|
| 1 (**active**) | `QGSP_BIC_HP`  | Neutrons all energies; Binary Cascade + HP thermal data |
| 2      | `FTFP_BERT_HP`  | Fritiof + Bertini cascade + HP thermal neutron data  |
| 3      | `Shielding`     | Dedicated neutron shielding, activation, full range  |

To switch physics list, edit `exampleB4e.cc`:
```cpp
// Uncomment ONE, comment the others:
auto physicsList = new QGSP_BIC_HP;
// auto physicsList = new FTFP_BERT_HP;
// auto physicsList = new Shielding;
```

---

## Output

Results are saved to **`B4neutron.root`** containing:

### Histograms
| Name      | Description                               |
|-----------|------------------------------------------|
| `Etarget` | Energy deposited in Iron target (MeV)    |
| `Edet`    | Energy deposited in BPoly detector (MeV) |
| `Ltarget` | Track length in Iron target (cm)         |
| `Ldet`    | Track length in BPoly detector (cm)      |

### Ntuple "B4"
Columns: `Etarget`, `Edet`, `Ltarget`, `Ldet` — one row per event.

Plot with ROOT:
```
root[0] .x plotHisto.C
root[0] .x plotNtuple.C
```

---

## Build & Run

```bash
# Build
mkdir B4e-build && cd B4e-build
cmake /path/to/B4e
make -j4

# Batch run (10000 events, produces B4neutron.root)
./exampleB4e -m run2.mac

# Interactive
./exampleB4e

# Multi-threaded (4 threads)
./exampleB4e -m run2.mac -t 4
```

---

## Files

```
B4e/
├── CMakeLists.txt
├── exampleB4e.cc            # Main — physics list selection here
├── exampleB4e.in            # Test macro
├── exampleB4e.out           # Reference output
├── run1.mac                 # Interactive run macro
├── run2.mac                 # Batch run macro (10000 events)
├── gui.mac                  # GUI settings
├── init_vis.mac             # Visualization initialization
├── vis.mac                  # Visualization settings
├── plotHisto.C              # ROOT macro — plot histograms
├── plotNtuple.C             # ROOT macro — plot ntuple
├── include/
│   ├── ActionInitialization.hh
│   ├── DetectorConstruction.hh
│   ├── EventAction.hh
│   ├── PrimaryGeneratorAction.hh
│   ├── RunAction.hh
│   └── SteppingAction.hh
└── src/
    ├── ActionInitialization.cc
    ├── DetectorConstruction.cc
    ├── EventAction.cc
    ├── PrimaryGeneratorAction.cc
    ├── RunAction.cc
    └── SteppingAction.cc
```

---

## Changes from B4a

| What | B4a (original) | B4e (this example) |
|------|---------------|-------------------|
| Particle | electron (e−) 300 MeV | **neutron 100 MeV** |
| Physics list | FTFP_BERT | **QGSP_BIC_HP** (+ 2 options) |
| Geometry | 10-layer Pb/LAr calorimeter | **Fe slab + BPoly block** |
| Target material | Lead (G4_Pb) | **Iron (G4_Fe)** |
| Detector material | Liquid Argon | **Borated Polyethylene** |
| Detector size (Z) | 150 mm | **205 cm** |
| Detector size (XY) | 10 cm × 10 cm | **50 cm × 50 cm** |
| Layers/Replica | Yes (10 layers) | **No — single compact block** |
| Output file | B4.root | **B4neutron.root** |
| Namespace | B4a | **B4e** |
