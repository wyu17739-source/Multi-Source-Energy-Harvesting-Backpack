# Experiment guide

[Home](../README.md) · [V2.1 coverage](coverage.csv) · [Appendix E records](evidence.csv) · [Source hashes](sources.csv)

Use the experiment number to find a subsystem and the E number to locate the corresponding observation in Appendix E. The 75 entries include open questions and historical plans. They do not represent 75 completed experiments. The archive contains selected underlying files, with additional observations summarized in the index.

## Power path

| Group | Available files | What to check |
|---|---|---|
| EXP-01 · E008–E012 | [Input selection and diode readings](oring.csv) | Compare single-source and paired-source observations. Reverse bias alone cannot quantify leakage current. |
| EXP-02 · E013–E016 | [Charger and holder observations](charger.csv) | At 5.008 V the recorded 2.258 mA was module input current. Cell current and the full charging profile remain unknown. |
| EXP-03 · E017–E022 | [Bench checks](boost-bench.csv) · [Battery and load](boost-cell.csv) | H8 measured 4.96 V under a light resistive load. BAT03 lacks simultaneous battery voltage and current, so efficiency cannot be calculated for that run. |
| EXP-05 · E032–E037 | [Bench table](solar-bench.csv) · [Ripple metrics](buck-metrics.csv) · [Power calculations](solar-load.csv) | B03 used a controlled input. B04 used the panel. Compare measurements only within their stated conditions. |
| EXP-06 · E038–E045 | [Bench table](crank-bench.csv) · [Derived metrics](crank-metrics.csv) · [S06 reproduction](../analysis/README.md) | S06 measured J2 under 488 Ω. S07 records decay after cranking stopped. The voltage window and the 4.50 V hold threshold answer different questions. |

## Monitoring and standalone sources

| Group | Available files | What to check |
|---|---|---|
| EXP-04 · E023–E031 | [ADC BOM](../hardware/adc-bom.csv) · [RC model](adc-rc-model.csv) · [F01 timing](f01-timing.csv) · [F01 LED observations](f01-led.csv) · [F02 application](../firmware/README.md) | RC results are simulated. F01 times are host reception times. The later F02 photo verifies display operation with open inputs. |
| EXP-07 · E046–E052 | [Panel readings](solar-bench.csv) · [Load calculations](solar-load.csv) · [Photos](../assembly/README.md) | B01 records polarity and open circuit. B02 uses a single resistance. Irradiance and angle varied. |
| EXP-08 · E053–E058 | [Slow](slow.csv) · [Normal](normal.csv) · [Fast](fast.csv) · [Commutation detail](commutation.csv) | These are generator open-circuit traces. The speed labels describe manual effort. No tachometer measurement was recorded. |
| EXP-09 · E059–E066 | [Trial table](piezo.csv) · [Seven source traces](02_Scope_Waveforms/) | Use the trial table's inclusion flag to separate the pilot, repeated presses and other captures. Voltage across a high impedance does not establish delivered power. |

**ENV-00 and SYS-01.** The [evidence index](evidence.csv) retains environment checks E001–E007 and the outstanding system audit and demonstration items E067–E075. Instrument addresses, device credentials and private bench logs are excluded.

## Reading the files

- The E identifiers refer to the V2.1 draft. Within each source table, preserve the original test, trial or run identifiers.
- `ARCHIVE` identifies a transcribed project record. Check its result and limitation columns for the measurement method. `DERIVED` marks calculations. `SIMULATED`, `LITERATURE`, `OMITTED` and `UNVERIFIED` distinguish the remaining evidence types.
- Empty fields and `NA` denote missing or inapplicable values. Use the stated units. Do not substitute zero.
- [Source hashes](sources.csv) refer to the local source artifacts, including a ZIP for the charger record. [Package hashes](../SHA256SUMS) refer to the distributed files. The piezo table retains file-relative waveform names and original SHA-256 values.
