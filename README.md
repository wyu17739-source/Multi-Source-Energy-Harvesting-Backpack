# Multi-source energy harvesting backpack

**Capstone II · EEE414 · Group 5** &nbsp; / &nbsp; Engineering archive · 21 December 2026

[System design](docs/system.md) · [PCB drawings](hardware/README.md) · [Assembly](assembly/README.md) · [STM32 source](firmware/README.md) · [Experiments](experiments/README.md) · [Appendix index](docs/appendix.md)

The project explores whether a small photovoltaic panel and a hand crank can support a battery-assisted 5 V supply. Six separate boards let the team test source conditioning, input selection, storage, boost conversion and monitoring on the bench. The backpack is the intended application. The photographs document a **modular desktop prototype**.

| Solar conditioning · PCB-05 | Hand-crank conditioning · PCB-06 | Battery boost · PCB-03 |
|---|---|---|
| [![Solar buck converter on the bench](assembly/pcb05.jpg)](hardware/schematics/PCB-05.pdf) | [![Hand crank, regulator and resistive load](assembly/pcb06.jpg)](hardware/schematics/PCB-06.pdf) | [![Boost board with probe](assembly/pcb03.jpg)](hardware/schematics/PCB-03.pdf) |

## What the records show

| Engineering question | Evidence | Interpretation |
|---|---|---|
| What did the solar panel supply outdoors? | [10.79 V across 501 Ω](experiments/solar-load.csv) | Approximately 232.4 mW at that load, calculated from voltage and resistance. The 12.10 V open-circuit reading came from a separate step. |
| Did hand-crank speed affect the regulated output? | [Two 488 Ω trials](analysis/README.md) | From the trigger onward, 25.87% and 97.15% of samples fell within 4.75–5.25 V. These trials used different manual cranking rates. |
| Which application ran on the monitor? | [AdcMonitor source and rebuild](firmware/README.md) | The 13,548-byte image matches the recorded readback. [The OLED photograph](assembly/oled.jpg) shows the display with external sense inputs open. |
| What was tested separately? | [27 mm piezoelectric disc](experiments/piezo.csv) | The high-impedance measurements characterize voltage pulses. The disc has no connection to the six boards. |

The archive supports module-level findings. Complete solar-to-cell and crank-to-cell energy accounting, four-channel voltage calibration and final six-board operation remain unverified in this snapshot. [Test coverage](experiments/coverage.csv) records the limits of each claim.

## Follow a result from the report to the bench

For §4.5.6, start with Appendix E entries **E043–E044**. Compare the [two scope captures](analysis/README.md), inspect [R01](analysis/r01.csv) and [R02](analysis/r02.csv), then run the following command from the repository root with Python 3.10 or later.

```sh
python analysis/recheck.py
```

The script runs offline. It shows how excluding the first half-second changes the result. The [appendix map](docs/appendix.md) offers similar routes for the other modules.

## Using this archive

These materials accompany *Design and Development of a Multi-Source Renewable Energy Harvesting Backpack with Battery-Assisted Power Supply*. The report references follow working draft V2.1. The navigation is in English. Selected original records retain their Chinese notes, units, identifiers and missing values.

The [design notes](hardware/README.md) identify differences between drawings and assembled hardware. Review them before interpreting pin numbers or component values. The diagrams describe function and do not authorize live wiring.

[Provenance and reuse](docs/appendix.md#provenance-and-reuse) · [File checksums](SHA256SUMS)
