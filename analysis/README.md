# Hand-crank output under a 488 Ω load

**EXP-06 · C05 · S06** / Report V2.1 §4.5.6 / Appendix E, E043–E044

How often did the output of PCB-06 stay in the 4.75–5.25 V comparison band? With both records measured from the trigger, **25.87%** of R01 samples and **97.15%** of R02 samples fell in that band. Starting R02 half a second later excludes its early dip and raises that figure to **99.45%**.

| R01 · about 15 turns in 10 s | R02 · about 22–25 turns in 10 s |
|---|---|
| ![R01 scope capture showing recurring output dips](r01.png) | ![R02 scope capture showing an early dip and a steadier output](r02.png) |
| [R01 data](r01.csv) · E043 | [R02 data](r02.csv) · E044 |

The original scope screenshots show J3 rectified input in yellow and J2 output in cyan. The CSV files contain the cyan channel only. The turn counts are approximate operator observations.

## Reproduce the comparison

From the repository root, run the [offline analysis](recheck.py) with Python 3.10 or newer. It uses the standard library and reads only the two local CSV files.

```sh
python analysis/recheck.py
```

The script checks each SHA-256 digest and sampling interval, then applies both start times to each capture. Bold rows use the report's original time selections. Compare rows sharing a start time to control for the different cuts.

| Run | Start (s) | Samples | Mean (V) | Load power (mW) | Samples in 4.75–5.25 V | Complete window means ≥ 4.50 V |
|---|---:|---:|---:|---:|---:|---:|
| **R01 · E043** | **0.0** | 4,990 | 4.442 | 40.76 | 25.87% | 2,943 / 4,966 |
| R02 | 0.0 | 4,990 | 4.772 | 47.13 | 97.15% | 4,865 / 4,966 |
| R01 | 0.5 | 4,740 | 4.454 | 40.96 | 25.38% | 2,821 / 4,716 |
| **R02 · E044** | **0.5** | 4,740 | 4.832 | 47.86 | 99.45% | 4,716 / 4,716 |

## Reading the results

- **Measured data.** Each CSV preserves all 5,988 exported samples, including the pre-trigger interval. The columns are `time_s` relative to trigger and `ch2_voltage_V` across the load. Each calculation includes samples from its start time through 9.9972 s.
- **Derived power.** The calculation averages the squared voltage samples and divides by the measured load resistance of 488 Ω. It uses the original samples without smoothing or padding.
- **Two voltage criteria.** The comparison band counts individual samples, including both endpoints. The 4.50 V criterion counts means of 25 consecutive samples (about 50 ms) with a one-sample stride. Overlapping windows do not represent independent trials. Even when every window clears 4.50 V, the R02 mean of 4.832 V falls below the design target of 4.90–5.10 V.
- **Edge treatment.** The script also reproduces an earlier calculation that added 12 zeros at each end of the selected trace. This gives 58.98% for E043 and 99.54% for E044. The table uses only complete windows of measured values.

These two captures describe one resistive load on PCB-06. They cannot establish battery charge current, conversion efficiency, USB compliance or sustained performance over longer periods.

## Source records

The files are byte-for-byte copies with shorter filenames. The original acquisition index lists both CSV files as `MEASURED`. The script embeds their recorded SHA-256 digests. All statistics above are `DERIVED`.

| Evidence | Run ID | Measurement |
|---|---|---|
| E043 | `EXP06-C05-20261214T171146+0800-r01` | CH2 at J2, moderate clockwise cranking |
| E044 | `EXP06-C05-20261214T171402+0800-r02` | CH2 at J2, brisk clockwise cranking |
