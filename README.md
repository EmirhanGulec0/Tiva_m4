<p align="center"><img src="docs/lcd.jpg" width="420" alt="Tiva C LaunchPad driving a 16x2 character LCD"></p>

# Tiva_m4

Embedded C projects for the **Texas Instruments Tiva C LaunchPad (EK-TM4C123GXL, ARM Cortex-M4)**, from a first LED blink to a clock that is set over UART and reports the chip temperature to a PC.

Written with TivaWare and direct register access in Code Composer Studio. Comments in the code are in Turkish.

## Projects

| # | Project | What it does | Topics |
| --- | --- | --- | --- |
| 01 | [LED sequence](01-led-sequence) | Lights the red, blue and green LEDs in turn | GPIO output |
| 02 | [LED with registers](02-led-registers) | The same idea using registers only | Register access |
| 03 | [LED and button control](03-led-button-control) | SW1 runs the color sequence at three speeds, SW2 turns the LEDs on one by one | GPIO input, pull-up, PF0 unlock |
| 04 | [Button input](04-button-input) | SW1 turns on the blue LED | GPIO input |
| 05 | [Buttons with registers](05-button-registers) | SW1 selects green, SW2 selects blue | Register access |
| 06 | [Blink speed control](06-blink-speed-control) | SW1/SW2 change the blink time between 100 and 2000 ms in 100 ms steps | Debouncing |
| 07 | [Timer interrupt](07-timer-interrupt) | Flashes the blue LED every second from an interrupt | Timer0A, interrupts |
| 08 | [LCD driver basics](08-lcd-driver-basics) | First HD44780 driver, writes single characters | LCD, 4-bit mode |
| 09 | [LCD text and scrolling](09-lcd-text-scroll) | Writes two lines, then scrolls the display | LCD commands |
| 10 | [Blink speed on LCD](10-lcd-blink-speed) | Project 06 with the current blink time shown on the LCD | LCD, buttons |
| 11 | [LCD clock](11-lcd-clock) | Clock (hours, minutes, seconds) driven by a 1 s timer interrupt | Timer, interrupts, LCD |
| 12 | [UART echo](12-uart-echo) | Replies to each received character with the next one | UART |
| 13 | [UART clock and message](13-uart-clock-message) | The PC sets the clock and writes text on the LCD | UART packets, parsing |
| 14 | [ADC temperature](14-adc-temperature) | Reads the internal temperature sensor, averaging 4 samples | ADC, interrupts |
| 15 | [**UART and ADC telemetry**](15-uart-adc-telemetry) | Project 13 plus temperature on the LCD and sent to the PC every second | UART, ADC, timer, LCD |

## UART protocol (projects 13 and 15)

UART0 over the LaunchPad's USB port, 9600 baud, 8N1. Each packet from the PC ends with `\n`.

| Direction | Packet | Meaning |
| --- | --- | --- |
| PC → board | `S14:25:00` | Set the clock |
| PC → board | `VHello` | Show text on the second LCD line (up to 16 characters) |
| Board → PC | `OK` / `ERR` | Packet accepted / rejected |
| Board → PC | `HAZIR` | Board is ready (sent once at startup) |
| Board → PC | `T25` | Temperature in °C, every second (project 15) |

### Desktop app

A Windows app made in SharpDevelop (C#) through AI-assisted development. It sends the time and text and shows the temperature. The code is in [`desktop-app/MainForm.cs`](desktop-app/MainForm.cs).

To build it, create a Windows Forms project named `Tm4cUart` in SharpDevelop and replace the contents of its `MainForm.cs` with this file. The project template provides the other files.

<p align="center"><img src="docs/uart-desktop-app.png" alt="TM4C UART desktop app: time, data and temperature"></p>

## Wiring (16x2 LCD, 4-bit mode)

| LCD pin | Projects 09–11, 13–15 | Project 08 |
| --- | --- | --- |
| RS | PB0 | PB0 |
| E | PB1 | PB2 |
| RW | GND | PB1 |
| D4–D7 | PB4–PB7 | PB4–PB7 |

On-board parts: red LED PF1, blue LED PF2, green LED PF3, SW1 PF4, SW2 PF0. Project 14 includes the LCD driver but does not use the display.

## Build

1. Install [Code Composer Studio](https://www.ti.com/tool/CCSTUDIO) (projects were made with 12.8) and TivaWare 2.1.4.178.
2. In CCS choose **File → Import → CCS Projects** and select this folder.
3. If TivaWare is not in `C:\ti\TivaWare_C_Series-2.1.4.178`, update the include path and the `driverlib.lib` path in the project's build settings.
4. Build and flash over the LaunchPad's USB debug port.
