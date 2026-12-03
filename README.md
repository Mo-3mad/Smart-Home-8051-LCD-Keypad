<div align="center">

# Smart Home 8051 — I2C LCD, Keypad & UART Control

**AT89S52 / 8051 embedded home automation system integrating local 4×4 matrix keypad control, bit-banged I2C LCD status feedback, interrupt-driven 9600-baud UART/Bluetooth control, and 4-channel relay hardware in Keil µVision and Proteus.**

[![MCU](https://img.shields.io/badge/MCU-8051%20%2F%20AT89S52-0071C5?style=for-the-badge&logo=intel&logoColor=white)](main.c)
[![Firmware](https://img.shields.io/badge/Firmware-Embedded%20C%20(Keil%20C51)-10b981?style=for-the-badge)](uVision/uVision.uvproj)
[![Simulation](https://img.shields.io/badge/Simulation-Proteus%208%20%2B%20Hardware-38bdf8?style=for-the-badge)](Home_Automation.pdsprj)

[Firmware Source (`main.c`)](main.c) · [Compiled HEX (`main.hex`)](main.hex) · [Proteus Project (`Home_Automation.pdsprj`)](Home_Automation.pdsprj) · [Keil µVision Project](uVision/uVision.uvproj)

</div>

---

## Hardware Prototype & Schematic

<table>
  <tr>
    <td align="center" width="50%">
      <img src="4.jpg" alt="Real Breadboard Prototype with 8051, Relay Module, LCD, Keypad and HC-05" /><br/>
      <sub><b>Breadboard Hardware Build (8051, HC-05, 4-Ch Relay, I2C LCD, 4×4 Keypad)</b></sub>
    </td>
    <td align="center" width="50%">
      <img src="3.jpg" alt="Full Proteus Home Automation Schematic" /><br/>
      <sub><b>Proteus Schematic (AT89C51, 7805, ULN2003A Relays, HC-05, Display, Keypad)</b></sub>
    </td>
  </tr>
</table>

<details>
<summary>Additional Reference Diagrams (USBASP Programmer &amp; Reset/Crystal)</summary>

| Diagram | Description |
|---|---|
| [`1.jpg`](1.jpg) | USBASP programmer &amp; 10-pin ISP ribbon pinout (`Vcc, MOSI, RST, SCK, GND, MISO`) |
| [`2.jpg`](2.jpg) | Crystal oscillator (`33pF`) &amp; power-on reset (`100pF`, `10k`) stage detail |

</details>

---

## Overview

This embedded C controller manages household appliances (**Fan**, **Light**, **LED Blinking Alert**, and **Buzzer**) both locally via a **4×4 matrix keypad** with **I2C 16×2 LCD** telemetry (`"HELLO DR_ANAS"` boot banner) and wirelessly via **UART serial interrupts (`9600 baud`)** paired with an **HC-05 Bluetooth module**.

### Firmware Interfaces & Pinout (`main.c`)

| Peripheral / Appliance | 8051 Port / Pin | Logic / Protocol Details |
|---|---|---|
| **Fan** | `P2.0` | Active-LOW (`0` = ON, `1` = OFF) |
| **Light** | `P2.1` | Active-LOW (`0` = ON, `1` = OFF) |
| **Status LED (Blink)** | `P2.2` | Active-LOW, software toggle counter (`>= 10000`) |
| **Buzzer** | `P2.3` | Active-LOW (`0` = ON, `1` = OFF) |
| **I2C LCD (`0x4E`)** | `SDA = P1.0`, `SCL = P1.1` | Bit-banged I2C for PCF8574 (`0x27` << 1) in 4-bit HD44780 mode |
| **UART Serial (`9600 bps`)** | `RXD = P3.0`, `TXD = P3.1` | Timer 1 Mode 2 (`TH1 = 0xFD` @ `11.0592 MHz`), `serial_ISR interrupt 4` |
| **4×4 Matrix Keypad** | `R1..R4 = P3.0..P3.3`, `C1..C4 = P3.4..P3.7` | Row-scanned matrix returning `'1'..'D'` |

> **Hardware / Schematic Note:** In [`main.c`](main.c), keypad rows `R1/R2` map to `P3.0/P3.1` (shared with UART pins in standalone C testing), whereas the Proteus schematic ([`Home_Automation.pdsprj`](Home_Automation.pdsprj) / [`3.jpg`](3.jpg)) separates `HC-05` onto `P3.0/P3.1`, wires `KEYPAD-SMALLCALC` to `P1.2, P1.3, P3.2–P3.7`, uses an `OLED12832I2C` symbol on `P1.0/P1.1`, and drives three `OMIH-SH-112L` relays via `ULN2003A` + `7805` 5V regulation.

---

## Command Mapping (UART & Keypad)

| Trigger | Action | LCD Feedback |
|---|---|---|
| UART `'1'` / `'2'` · Keypad `'1'` / `'2'` | Turn **Fan** ON / OFF | `Fan ON` / `Fan OFF` |
| UART `'3'` / `'4'` · Keypad `'4'` / `'5'` | Turn **Light** ON / OFF | `Light ON` / `Light OFF` |
| UART `'5'` / `'6'` · Keypad `'7'` / `'8'` | Start / Stop **LED Blinking** | `LED Blinking` / `LED OFF` |
| UART `'7'` / `'8'` · Keypad `'*'` / `'0'` | Turn **Buzzer** ON / OFF | `BUZZER ON` / `BUZZER OFF` |
| Keypad `'3','6','9','#','A','B','C','D'` | Display team member IDs on LCD | Custom strings (`MOO`, etc.) |

---

## Repository Structure

```text
Smart-Home-8051-LCD-Keypad/
├── uVision/
│   ├── uVision.uvproj           # Keil µVision project targeting AT89S52
│   ├── uVision.uvopt            # IDE options
│   └── STARTUP.A51              # 8051 startup initialization code
├── main.c                       # Firmware source (261 lines: I2C LCD, Keypad, UART ISR, Relays)
├── main.hex                     # Compiled Intel HEX binary ready for flashing / Proteus
├── Home_Automation.pdsprj       # Proteus 8 circuit simulation
├── 1.jpg – 4.jpg                # ISP pinout, schematics & breadboard hardware photos
└── README.md
```

---

## Getting Started

1. **Simulate in Proteus:** Open [`Home_Automation.pdsprj`](Home_Automation.pdsprj), double-click the 8051 MCU (`AT89C51`, `11.0592 MHz`), load [`main.hex`](main.hex), and start simulation.
2. **Build in Keil µVision:** Open [`uVision/uVision.uvproj`](uVision/uVision.uvproj) (`AT89S52`, `REGX51.H`) and rebuild to regenerate `.hex` before flashing via USBASP.

---

## Author

**Mohamed Emad Fawzy**  
GitHub: [@Mo-3mad](https://github.com/Mo-3mad) · LinkedIn: [moo-emad](https://linkedin.com/in/moo-emad)
