"""Offline check of PCB-06 C05/S06 output-voltage captures, report §4.5.6."""

import csv
from hashlib import sha256
from math import isclose, isfinite
from pathlib import Path
from statistics import fmean, median


LOAD_OHM = 488
WINDOW = 25
CAPTURES = {
    "r01": "769d03a5d72201cc96f97c1510144617c4ddbeee6ca5eeecc00e547447e3ea8a",
    "r02": "b79fce8d4b86949556ba6479d573b0da8b170badf11c446774de2e07d8fd9b6a",
}


def load(run, digest):
    path = Path(__file__).with_name(run + ".csv")
    if sha256(path.read_bytes()).hexdigest() != digest:
        raise ValueError(f"{path.name}: SHA-256 mismatch. Check line endings or retrieve the original file.")
    with path.open(encoding="utf-8-sig", newline="") as stream:
        points = [(float(r["time_s"]), float(r["ch2_voltage_V"])) for r in csv.DictReader(stream)]
    if len(points) != 5988 or any(not isfinite(x) for pair in points for x in pair):
        raise ValueError(f"{run}: invalid sample count or value")
    steps = [b[0] - a[0] for a, b in zip(points, points[1:])]
    dt = median(steps)
    if not all(isclose(s, dt, rel_tol=1e-6) for s in steps) or round(0.05 / dt) != WINDOW:
        raise ValueError(f"{run}: unexpected time grid")
    return points


def hold_fraction(values):
    count = len(values) - WINDOW + 1
    hits = sum(fmean(values[i:i + WINDOW]) >= 4.50 for i in range(count))
    return f"{hits}/{count} ({100 * hits / count:.2f}%)"


def report(run, points, start):
    v = [volts for t, volts in points if t >= start]
    power = 1000 * fmean(x * x for x in v) / LOAD_OHM
    in_band = sum(4.75 <= x <= 5.25 for x in v)
    pad = [0.0] * (WINDOW // 2)
    print(f"{run.upper()}  t >= {start:.1f} s  n={len(v)}  mean={fmean(v):.3f} V  load={power:.2f} mW")
    print(f"  Samples in 4.75-5.25 V    {in_band}/{len(v)} ({100 * in_band / len(v):.2f}%)")
    print(f"  Means >= 4.50 V, complete {hold_fraction(v)}")
    print(f"  Means >= 4.50 V, padded   {hold_fraction(pad + v + pad)}")


if __name__ == "__main__":
    for name, expected_hash in CAPTURES.items():
        trace = load(name, expected_hash)
        for cut in (0.0, 0.5):
            report(name, trace, cut)
