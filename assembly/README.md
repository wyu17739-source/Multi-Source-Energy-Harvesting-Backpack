# Assembly and bench photographs

[Home](../README.md) · [Electrical drawings](../hardware/README.md) · [Photograph identifiers and hashes](index.csv)

These are separate stages of construction and testing. No photograph in this selection establishes a completed six-board installation. Click a photograph to inspect the original file.

| PCB-01 · input selection | PCB-02 · cell holder and protected charging | PCB-03 · boost stage |
|---|---|---|
| ![PCB-01 assembly](pcb01.png) | ![PCB-02 with holder empty](pcb02.webp) | ![PCB-03 individual bench setup](pcb03.jpg) |
| Carrier and USB-C input | Holder empty, module fitted | No-load probe setup |

| PCB-04 · assembled monitor | PCB-04 · cold-start display |
|---|---|
| ![Monitor with Blue Pill and OLED](pcb04.jpg) | ![OLED with external inputs open](oled.jpg) |
| Rev A board, 16 December 2026 | E030, 18 December 2026. The SOLAR reading is 0.13 V with J1–J4 open. |

| PCB-05 · solar conditioning | PCB-06 · hand-crank conditioning |
|---|---|
| ![LM2596 carrier with measurement leads](pcb05.jpg) | ![Crank and 488 ohm load](pcb06.jpg) |
| Input from a controlled bench setup | S06, generator and 488 Ω load |

## Source tests

| Outdoor panel | Paper shading | Hand crank | Independent piezo bench |
|---|---|---|---|
| ![Open panel in sunlight](solar.jpg) | ![Panel with paper cover](shading.jpg) | ![Generator under test](generator.jpg) | ![Separate disc and probe](piezo.jpg) |
| B01-T01 · 11.58 V | B01-T02 · 8.59 V | C01 · open circuit | D01 · high impedance |

The [solar observations](../experiments/solar-bench.csv) distinguish these open-circuit photographs from the separate 501 Ω test. The [experiment guide](../experiments/README.md) maps each source to its records.
