# Appendix guide

[Home](../README.md) · [Experiment coverage](../experiments/coverage.csv) · [Evidence index](../experiments/evidence.csv)

The identifiers follow the Capstone II working draft V2.1. Page numbers can change with layout. Use the section, board and evidence IDs to match the documentation to the report.

| Appendix | Included here | Scope |
|---|---|---|
| A · Parts | [ADC component selection](../hardware/adc-bom.csv) | Selected monitoring components. The full procurement list stays with the project. |
| B · Electrical schematics | [Six PDF sheets](../hardware/schematics/) | Read the [revision notes](../hardware/README.md) alongside the original drawings. |
| C · Manufacturing | [Layouts](../hardware/layouts/) · [Gerber ZIPs](../hardware/gerbers/) · [Selected pin nets](../hardware/pin-nets.csv) | Separate exports by board. |
| D · Assembly | [Photo gallery](../assembly/README.md) | Carrier assemblies and individual bench setups. |
| E · Experimental records | [Experiment guide](../experiments/README.md) | 75 indexed entries with selected measurements, limitations and missing evidence. |
| F · STM32 firmware | [Build and signal map](../firmware/README.md) · [Source](../firmware/Core/Src/) · [Flowchart](system.md#pcb-04-firmware-flow) | F02 application snapshot. No bootloader image. |
| G · Calculations | [Hand-crank reproduction](../analysis/README.md) · [Solar load table](../experiments/solar-load.csv) | A reproducible calculation and selected processed records. |
| H · Safety | [Hardware review notes](../hardware/README.md) | Technical context only. Formal risk assessment remains separate. |
| I · Management | Project records retained locally | Purchase receipts and identifying details are excluded. |
| J · Revisions | [Drawing differences](../hardware/README.md) · [Experiment limits](../experiments/evidence.csv) | Selected discrepancies and retest outcomes. |
| K · Traceability | [Test-to-section map](../experiments/coverage.csv) | Literature files remain outside this package. |
| L · Demonstration | [System diagram](system.md) · [Bench observations](../assembly/README.md) | Final system demonstration is pending in this snapshot. |

## Three ways to check a result

1. **§4.4.3 · E049.** Locate B02-T05 in the [panel records](../experiments/solar-bench.csv). Compute 10.79² / 501 W and compare with [232.38 mW](../experiments/solar-load.csv).
2. **§4.5.6 · E043–E044.** Recalculate the two [hand-crank traces](../analysis/README.md) with identical start times, then repeat with the historical windows.
3. **§4.10.4 · E029–E031.** Compare the [application image digest](../firmware/README.md) with an offline rebuild. Inspect the [OLED photo](../assembly/oled.jpg) separately. Neither establishes measurement accuracy.

## Provenance and reuse

Board files, photographs and bench data come from the Group 5 project archive. The export preserves original measurements and records selected transformations in [sources.csv](../experiments/sources.csv). The navigation, diagrams, packaging, build adaptation and offline recheck utility were prepared with AI assistance for engineering review. They require author review under the course rules before use in assessed work.

No repository-wide license is granted. Existing third-party notices and component terms apply. The STM32 SDK is obtained separately. This selection excludes personal records, purchased literature, live instrument settings and internal automation logs.
