# Six-board hardware archive

The prototype has two renewable inputs. PCB-05 and PCB-06 condition the solar and hand-crank sources. PCB-01 combines enabled inputs with a separate USB charging fallback. PCB-02 handles the cell and protection interface. PCB-03 supplies the 5 V rail. PCB-04 measures four voltages and displays them on the OLED. The piezoelectric experiment runs on a separate bench with no electrical connection to these boards.

## Drawing index

The PDFs are original sheets from the 2026-12-01 export. Each PNG shows one CAD view. The ZIPs preserve the original EasyEDA fabrication exports with copper, mask, silkscreen, outline, drill and flying-probe data. The dates below identify the ZIP exports. The drawings and manufacturing archives record separate design stages.

| Board | Function | Schematic | Layout | Fabrication archive |
| --- | --- | --- | --- | --- |
| PCB-01 | SS34 source selection and USB-C fallback | [PDF](schematics/PCB-01.pdf) | [PNG](layouts/PCB-01.png) | [2026-11-10](gerbers/PCB-01.zip) |
| PCB-02 | Six-terminal TP4056 module and 1S 18650 holder | [PDF](schematics/PCB-02.pdf) | [PNG](layouts/PCB-02.png) | [2026-11-12](gerbers/PCB-02.zip) |
| PCB-03 | MT3608 boost stage and fused USB-A output | [PDF](schematics/PCB-03.pdf) | [PNG](layouts/PCB-03.png) | [2026-11-11](gerbers/PCB-03.zip) |
| PCB-04 | STM32F103, OLED, voltage dividers and supply selector | [PDF](schematics/PCB-04.pdf) | [PNG](layouts/PCB-04.png) | [2026-11-10](gerbers/PCB-04.zip) |
| PCB-05 | Solar input and LM2596 regulator | [PDF](schematics/PCB-05.pdf) | [PNG](layouts/PCB-05.png) | [2026-11-11](gerbers/PCB-05.zip) |
| PCB-06 | Hand-crank input, SS34, SMBJ15A and MP1584 regulator | [PDF](schematics/PCB-06.pdf) | [PNG](layouts/PCB-06.png) | [2026-11-12](gerbers/PCB-06.zip) |

The PCB-03 view comes from design archive image PCB03-IMG-050. An earlier folder labelled PCB-03 held a duplicate of the STM32 board view. The board titles and component labels distinguish the two.

## What the monitor measures

The [ADC component selection](adc-bom.csv) contains 12 entries from the 2026-12-15 frozen BOM. Use these design values when reading the firmware. The PCB-04 PDF still shows 100 kΩ and 100 nF for the upper solar resistor and capacitor, and 10 kΩ and 100 nF for the upper system resistor and capacitor. These values changed after the drawing export.

| Input | Signal | MCU pin | Upper / lower resistance | Filter | Nominal input-to-ADC voltage ratio |
| --- | --- | --- | --- | --- | --- |
| J1 | SOLAR_RAW | PA0 | 56 / 10 kΩ | 470 nF | 6.6 |
| J2 | CRANK_RECT | PA3 | 100 / 10 kΩ | 100 nF | 11 |
| J3 | BAT_PROT | PB0 | 10 / 10 kΩ | 100 nF | 2 |
| J4 | SYS_5V | PA1 | 12 / 10 kΩ | 220 nF | 2.2 |

Each ratio is calculated as (R upper + R lower) / R lower. The ratios are nominal. Establishing accuracy requires reference measurements on the assembled board. PA1 monitors the boost rail. The PCB-04 schematic shows no INA219, and four voltage readings alone cannot establish charging current, harvested energy or efficiency.

## Reading the interfaces

The [pin and net extract](pin-nets.csv) lists selected connector, jumper, terminal, switch, diode, fuse and module pins from each ZIP's `FlyingProbeTesting.json`. Duplicate pin records with the same net appear once. Generated names such as `NET_1` are local to one board.

> **Check polarity before use.** PCB-01 J3 pin 1 is GND and pin 2 is CHG_5V_BUS. PCB-02 J1 pin 1 is CHG_5V_BUS and pin 2 is CHG_RET. Matching pin numbers across these connectors would reverse the supply. Verify the actual harness and board markings with all sources disconnected and residual voltage checked.

- **PCB-01.** The H5–H7 note on the original sheet is obsolete. H4 enables the USB fallback, H5 solar and H6 hand-crank. The design has no active H7 piezo input. The fitted F1 part and C1 value require confirmation.
- **PCB-02.** Keep CHG_RET, cell B− and protected OUT− distinct during return-path review. The board export names the protected return `NET_1` and the drawing calls it BAT_PROT_RET. Never bridge B− to OUT− through test equipment, USB or monitor grounds. Simultaneous charging and load operation remain unverified.
- **PCB-03.** SYS_5V feeds the monitor upstream of F1. USB_OUT_5V is downstream. Confirm the fitted C13 and F1 characteristics before interpreting load capability.
- **PCB-04.** The ON–ON selector chooses SYS_5V or the monitor's external USB-C supply. Selecting an unpowered external input leaves the other boards energized if their sources remain connected.
- **PCB-05.** J3 reads the raw panel voltage upstream of D1 and SW1. The sense lead can remain live with SW1 open.
- **PCB-06.** J3 reads the node after one SS34 diode and before the buck regulator. The design assumes the specified generator polarity. Confirm R18 population, C2 solder clearance and U1 polarity on the physical unit.

These files document the prototype for review. The archive does not establish manufacturing readiness, assembled continuity or system-level protection performance.
