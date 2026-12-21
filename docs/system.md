# Power and measurement paths

[Home](../README.md) · [Schematics and archived layouts](../hardware/README.md) · [Photographs](../assembly/README.md)

## System architecture

Solid arrows follow the intended power paths. Dashed arrows show voltage sensing. The switch on PCB-04 selects the monitor supply only. The diagram omits return wiring and shows the two roles of the battery interface without assuming simultaneous charging and discharging.

```mermaid
flowchart LR
    PV[Solar panel] --> S["PCB-05 · LM2596"]
    G[Hand crank] --> C["PCB-06 · MP1584"]
    S --> OR{"PCB-01 · SS34"}
    C --> OR
    U["USB-C 1 · backup"] --> OR
    OR -->|CHG_5V_BUS| B["PCB-02 · TP4056 and 1S cell"]
    B -->|BAT_PROT| D["PCB-03 · MT3608"]
    D -->|SYS_5V| F[PTC fuse]
    F --> A[USB-A load]
    D -->|SYS_5V| SW{SPDT}
    X["USB-C 2 · monitor"] --> SW
    SW --> M["PCB-04 · STM32 and OLED"]
    PV -. SOLAR_RAW .-> M
    C -. CRANK_RECT .-> M
    B -. BAT_PROT .-> M
    D -. SYS_5V .-> M
```

The panel sense point precedes the solar blocking diode. The crank sense point follows the series diode and precedes the MP1584. The boost sense point precedes the USB fuse. A change at one of these points alone cannot identify which source is charging the cell.

**Independent experiment.** A single 27 mm piezoelectric disc was observed with a high-impedance probe. Its [waveform records](../experiments/piezo.csv) belong to EXP-09. No piezo signal enters PA1 or the charging bus.

## PCB-04 firmware flow

```mermaid
flowchart TD
    A[Boot application] --> B[Initialize peripherals and check OLED]
    B --> C[Calibrate ADC1 internally]
    C --> D[Poll existing LED command handler]
    D --> E{Row update due?}
    E -->|No| D
    E -->|Yes| F[Select next input and discard first conversion]
    F --> G[Accumulate 16 conversions]
    G --> H{Acquisition status}
    H -->|Valid| I[Scale mean code using nominal reference and divider]
    H -->|Clipped| J[Mark SAT]
    H -->|Failure| K[Mark ERR]
    I --> L[Update one OLED row]
    J --> L
    K --> L
    L --> M[Emit diagnostic record and advance row]
    M --> D
```

[Main loop](../firmware/Core/Src/main.c) · [ADC conversion](../firmware/Core/Src/adc_monitor.c) · [Display driver](../firmware/Core/Src/oled_f01.c) · [Selected components](../hardware/adc-bom.csv)

The monitoring application cycles through SOLAR, CRANK, BAT and BOOST. Each row refreshes about every 400 ms. These sequential estimates cannot resolve fast switching events. The serial messages belong to the archived application. Further UART experiments fall outside this Capstone snapshot.
