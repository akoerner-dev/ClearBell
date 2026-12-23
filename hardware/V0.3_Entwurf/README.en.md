# ClearBell V0.3 — draft: from 4 layers to 2

🇩🇪 [Deutsche Fassung](README.md) · ⬅️ [Back to the project page](../../README.en.md)

> 🚧 **Work in progress as of 23 Dec 2026, not meant for building.** None of this has been fabricated or released
> for fabrication, so there are no manufacturing files yet. The generation that was fabricated, tested and brought up
> is **V0.2** ([`Ausseneinheit/`](../Ausseneinheit/), [`Inneneinheit/`](../Inneneinheit/)).

**Goal of V0.3:** both boards should get by with **2 copper layers instead of 4**, that is, with tracks on the top and
bottom only. The principle behind it: as few layers as possible, more only for a good reason. The tracks in this folder
were routed by a program, not by a person.

| Outdoor unit, 2 layers | Indoor unit, 2 layers |
|---|---|
| ![Outdoor unit V0.3, top](../../docs/img/v0.3_aussen_3d.png) | ![Indoor unit V0.3, top](../../docs/img/v0.3_innen_3d.png) |
| ![Outdoor unit V0.3, bottom](../../docs/img/v0.3_aussen_3d_unten.png) | ![Indoor unit V0.3, bottom](../../docs/img/v0.3_innen_3d_unten.png) |

---

## Status

| | Outdoor unit | Indoor unit |
|---|---|---|
| State | basis for further work | first trial result, still to be reworked |
| Schematic | V0.2 with changes (see below) | V0.2, unchanged |
| Placement | 8 parts moved, 28 test points removed | V0.2, unchanged |
| KiCad board check (DRC) | 0 errors, 0 open connections, 3 warnings about silkscreen at the edge (1 of them deliberately accepted) | 0 errors, 0 open connections, 1 deliberately accepted warning about silkscreen at the edge |
| KiCad schematic check (ERC) | 0 errors, 3 warnings | 0 errors, 1 warning |
| Board matches schematic | yes | yes |

Compared with the fabricated boards:

| | Outdoor V0.2 | Outdoor V0.3 | Indoor V0.2 | Indoor V0.3 |
|---|---:|---:|---:|---:|
| Copper layers | 4 | **2** | 4 | **2** |
| Thickness | 1.6 mm | 1.0 mm | 1.6 mm | not decided |
| Vias | 400 | 80 | 360 | 73 |
| of which ground | 350 | 45 | 331 | 48 |
| Total track length | 1288 mm | 924 mm | 525 mm | 533 mm |

The copper images show the bottom side as seen from above through the board; the 3D views above show it from below.

**Outdoor unit**

![Copper layers of the outdoor unit V0.3](../../docs/img/v0.3_aussen_kupfer.png)

**Indoor unit**

![Copper layers of the indoor unit V0.3](../../docs/img/v0.3_innen_kupfer.png)

---

## How the layout was made

The tracks are routed by **boardkit**, a Python toolchain for KiCad written for this project and others (not public
yet). It plans all connections together, works on a copy only and has KiCad itself check every result.

- **Ground first.** With 2 layers, the two ground planes of V0.2 are gone. The bottom side therefore stays as closed as
  possible, and under fast signals (USB, I2S clocks, microphone) the ground plane may be interrupted by 1.6 mm at most.
- **Outdoor placement changed.** Microphone to the right of the controller, amplifier and speaker connector to the left.
  Only then did all connections fit on 2 layers. The controller's pin assignment is unchanged, so the firmware needs no
  adaptation for this.
- **Not robust yet.** Shifting the same board by just a few hundredths of a millimetre usually leaves one USB connection
  open: 5 of 16 shifted positions were routed completely. Half of them had been used to improve the program; of the eight
  positions it had not seen before, only one succeeded. The aim is a router that works reliably after layout changes
  and on other boards, too.

---

## Already decided for V0.3

The identifiers (B-xx) are those of the internal V0.3 backlog.

Terms: *ground* is the common reference of all signals, usually a large copper area. A *via* connects top and bottom.
*VBUS* is the 5 V line of USB, *I2S* the digital audio link to the amplifier.

| Item | Outdoor | Indoor |
|---|---|---|
| **B-26 Two layers:** 2 copper layers instead of 4 | in the draft | in the draft, as a first result |
| **B-27 No test points:** no permanently planned test points | done | open |
| **B-24 USB test points:** none on D+/D− | done | open |
| **B-23 Amplifier ground pad:** one via from the MAX98357A pad to the ground plane on the bottom | done | open: V0.2 has one there, the router placed none |
| **LED series resistors** 1 kΩ instead of 750 Ω, one part value fewer | done | open |
| **Capacitors:** types with better availability, for 100 nF among others | open (BOM) | open (BOM) |
| **B-17 Ground slot, indoor:** the 3.3 V trace that interrupts the inner ground plane in V0.2 disappears together with the inner layers | — | in the draft |
| **B-16 Door opener location:** the driver stays on the outdoor board, protection comes from how the housing is mounted | decided on 22 Dec 2026 | — |

---

## Open before any fabrication

**Layout**

| Item | What it is about |
|---|---|
| I2S data line | `I2S_DOUT` is not on the list of fast signals yet. Along the track, the ground plane on the opposite side is interrupted by 2.1 mm (outdoor) and 4.1 mm (indoor); the nearest ground via at the layer change is 5.4 mm and 4.0 mm away. |
| Areas without ground plane | On the top side, the ground plane is missing in three places outdoors (122, 18 and 10 mm²) and in one indoors (roughly 15 mm²). |
| Input capacitor, indoor | As in V0.2, C_IN1 sits at the wrong end of the voltage regulator, 2.9 mm from its supply pin; right next to it is recommended. |
| **B-29 Regulator ground, indoor** | On the top side, the regulator's ground pin, C_IN1 and C_OUT1 sit on three separate ground areas, joined only through vias and the bottom side. In V0.2 they shared one area. This can mean more interference and heat; the connection should run directly on the top side. |
| **B-28 Thermal reliefs** | Change the ground connection of small parts so that both ends heat up evenly during soldering; affects CinX1, CoutX1 and Cvcc1 (outdoor). |
| Microphone capacitor, outdoor | C_MIC1 sits further away from the microphone than recommended. |
| **B-20 Mounting holes, outdoor** | As in V0.2, there are two 5 mm holes. Position, size and number still have to match the housing. |
| **B-21 Mounting holes, indoor** | Do the two existing M3 holes fit the housing, and is the USB-C socket flush? |
| Layer stack, indoor | The indoor board file still lists the layers and thickness of V0.2; it is routed on 2 layers. |

**Circuit**

| Item | What it is about |
|---|---|
| **B-18 VBUS back current** (outdoor) | Measured on V0.2: the open service USB socket sits at 0.97 V instead of below 0.2 V. Remedy: a smaller discharge resistor or a diode with less leakage. |
| **B-19 VBUS overshoot** (indoor) | Measured on V0.2: when plugged in, the 5 V supply overshoots to at least about 5.9 V; the regulator tolerates 6 V at most. Remedy: damping at the input or a regulator with more headroom. |
| **B-25 Signal data** | State clock, edge time and current per net in the schematic, so that the tool routes the noisiest signals first. |
| Schematic notes | The outdoor note on LED current still assumes 750 Ω, and the "TESTPOINTS" frame there is empty. |

**Parts and fabrication**

| Item | What it is about |
|---|---|
| **B-13 Availability** | Mandatory before any fabrication: two sources with sufficient stock for every part. |
| **B-12/B-14 Cost** | Review all blocks for cost, for example the outdoor power supply, the indoor microphone and the terminals. |
| Bill of materials | There is none for V0.3 yet. |
| Material and thickness | Clarify 2 layers at 1.0 mm with the manufacturer, how well the USB socket holds at 1.0 mm, and whether the via in the ground pad gets plugged. |
| Access to boot pins and serial port | Without test points, the outdoor unit is left with USB and its two buttons. Check whether that is enough for bring-up. |

**Can only be shown on a fabricated board:** radiated emissions, heating, the USB connection and microphone quality on
2 layers.

---

## Ideas for later

Collected, but not promised for V0.3:

- **B-01 ESP32-S31** instead of the ESP32-S3, to be reviewed in 2027 at the earliest
- **B-02 MAX98365** as a possible successor of the amplifier
- **B-03 Intercom**, half duplex at first; both units already carry microphones
- **B-04 Voice control**, with recognition running on a separate computer in the house
- **B-05 Touch shielding**, in case the buttons drift in damp weather
- **B-06 Camera**, **B-07 battery operation**, **B-08 cloud connection**
- **B-15 Remote opening on iOS**; today it works through an Android app
- **B-22 Ring feedback:** a separate tone when the indoor unit does not answer but the resident was notified by phone
- **B-09 Sale** is not planned; among other things it would require CE and radio approval

Rejected: **B-10 Amplifier from 5 V** (it is loud enough) and **B-11 Button lighting**.

---

## Files

```
V0.3_Entwurf/
├── Ausseneinheit/   outdoor: ClearBell_V0.3_Aussen (.kicad_pro, .kicad_sch, .kicad_pcb, .kicad_dru), Schaltplan.pdf
└── Inneneinheit/    indoor:  ClearBell_V0.3_Innen  (same)
```

KiCad 10. The [notes on the project page](../../README.en.md#notes) on 3D models and libraries apply here, too.
