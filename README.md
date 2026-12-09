### v0.3.0 - CRSF Packet Encoder (2026-12-08)

- Added crsf.c and crsf.h.
- Implemented CRC-8/DVB-S2 (Polynomial 0xD5).
- Implemented 16-channel 11-bit packing.
- Implemented 22-byte RC channel payload.
- Implemented 26-byte CRSF RC packet generation.
- Verified CRC and channel payload independently.
- UART transmission remains disabled.

### v0.2.9 - RC Channel Monitor (2026-12-08)

- Added Nextion Channel Monitor page.
- Added 16-channel numeric and progress bar displays.
- Implemented page navigation.
- Added 0x66 page ID packet handling.
- Implemented page-specific LCD updates.
- Added forced refresh on page transitions.
- Optimized LCD updates using cached values.
- Removed legacy touch counter test.
- Added placeholder SETTINGS button.
- ARM and throttle outputs remain disabled.


### v0.2.8 - Model Profile & AUX Channel Mapping (2026-12-08)

- Added rc_model.c and rc_model.h.
- Added four model profiles:
  - AIRPLANE
  - CAR
  - HELICOPTER
  - CUSTOM
- Implemented D-Pad model selection.
- Added model status display on Nextion LCD.
- Restricted model switching to DISARMED state.
- Separated channel mapping by model profile.
- Implemented CUSTOM AUX channel mapping.
- Added momentary, toggle, analog and 3-state controls.
- Kept motor arming and throttle output disabled.
- Other model mappings reserved for future development.

### v0.2.7 - Button Edge Detection (2026-12-08)

- Added Gamepad_Update().
- Added Gamepad_JustPressed().
- Added Gamepad_JustReleased().
- Implemented rising and falling edge detection.
- Prevented false press events on reconnection.
- Verified button press and release counters.

### v0.2.6 - ARM Status Display (2026-12-08)

- Redesigned Nextion LCD layout.
- Updated joystick display fonts.
- Added ARM status text component.
- Implemented RC_Safety_UpdateLCD().
- Added color-coded ARM request status.
- Optimized LCD updates on state changes.
- Actual motor arming remains disabled.

### v0.2.5 - CSC Safety Controller (2026-12-08)

- Added rc_safety.c and rc_safety.h.
- Implemented DJI-style Combination Stick Command.
- Implemented 2-second ARM request detection.
- Implemented ARM request state latching.
- Implemented L1 + R1 DISARM command.
- Added startup and reconnection safety logic.
- Actual motor arming remains disabled.

### v0.2.4 - RC Channel Mapping (2026-12-08)

- Added rc_channels.c and rc_channels.h.
- Implemented 16-channel AETR mapping.
- Implemented RC channel range conversion (172-1811).
- Added individual joystick center calibration.
- Calibrated Yaw center to 121.
- Implemented dead zone (±5).
- Implemented basic failsafe channel values.
- Kept throttle at minimum and ARM disabled.

### v0.2.3 - Nextion Driver Refactoring (2026-12-08)

- Added nextion.c and nextion.h.
- Separated UART communication from main.c.
- Added reusable Nextion display APIs.
- Implemented interrupt-based touch packet parsing.
- Simplified application-level LCD and touch handling.


### v0.2.2 - PS4 Button and Trigger Support (2026-12-08)

- Added PS4 button bit mask definitions.
- Implemented Gamepad_GetButtons().
- Implemented Gamepad_IsPressed().
- Implemented Gamepad_GetDPad().
- Added L2/R2 analog trigger support.
- Verified button and trigger data using Live Expressions.
- Confirmed real-time HID data processing.


\# JRX FPV Controller



DIY FPV Radio Controller based on STM32F407, Nextion HMI, PlayStation 5 DualSense, and ExpressLRS.



Developed by JRX Diagnostics.



\*\*Current Version:\*\* v0.1.0



\## 1. Project Objective



Develop a customizable FPV radio controller from scratch using embedded hardware, USB Host communication, and the CRSF protocol.



\## 2. Hardware



| Component | Specification |

|---|---|

| MCU Board | STM32F407G-DISC1 |

| Processor | ARM Cortex-M4 |

| CPU Clock | 168 MHz |

| Flash Memory | 1 MB |

| RAM | 192 KB |

| Display | Nextion NX4024K032\_011R |

| Resolution | 400 × 240 |

| Input Controller | PS5 DualSense (Planned) |

| RF Module | ExpressLRS (Planned) |



\## 3. Development Environment



\- STM32CubeIDE 2.3.0

\- STM32CubeMX 6.19.0

\- STM32CubeF4 V1.28.3

\- Nextion Editor 1.68.2

\- C Programming Language

\- Git / GitHub

\- Windows 11



\## 4. Hardware Architecture



&#x20;   PS5 DualSense

&#x20;        |

&#x20;     USB Host

&#x20;        |

&#x20;   STM32F407 -------- UART -------- Nextion LCD

&#x20;        |

&#x20;    UART / CRSF

&#x20;        |

&#x20;   ELRS TX Module

&#x20;        |

&#x20;     RF Link

&#x20;        |

&#x20;   ELRS Receiver

&#x20;        |

&#x20;   Flight Controller



\## 5. GPIO Configuration



| Pin | Function |

|---|---|

| PD12 | Green LED |

| PD13 | Orange LED |

| PD14 | Red LED |

| PD15 | Blue LED |

| PA2 | USART2 TX |

| PA3 | USART2 RX |

| PA11 | USB OTG FS DM |

| PA12 | USB OTG FS DP |



\## 6. Nextion Wiring



| Nextion | STM32 |

|---|---|

| +5V | 5V Power Supply |

| TX | PA3 |

| RX | PA2 |

| GND | Common GND |



UART configuration: 9600 bps, 8N1.



\## 7. Repository Structure



&#x20;   FPVProj/

&#x20;   ├── JRX\_FPV\_Controller/

&#x20;   │   ├── Core/

&#x20;   │   ├── Drivers/

&#x20;   │   ├── Middlewares/

&#x20;   │   └── JRX\_FPV\_Controller.ioc

&#x20;   ├── Nextion/

&#x20;   │   └── JRX\_FPV\_Display.HMI

&#x20;   ├── .gitignore

&#x20;   └── README.md



\## 8. Development Roadmap



\### v0.1.0 — Hardware Foundation



\- \[x] STM32 development environment

\- \[x] System clock configuration

\- \[x] LED chaser test

\- \[x] USART2 configuration

\- \[x] Nextion bidirectional communication

\- \[x] Nextion brightness control

\- \[x] RGB565 graphics test

\- \[x] Nextion GUI development

\- \[x] microSD firmware update

\- \[x] GitHub repository setup



\### v0.2.0 — Input Controller



\- \[ ] PS5 DualSense USB Host connection

\- \[ ] HID report parsing

\- \[ ] Joystick axis processing

\- \[ ] Button processing

\- \[ ] Real-time LCD monitoring



\### v0.3.0 — RF Communication



\- \[ ] CRSF packet encoder

\- \[ ] ExpressLRS TX module integration

\- \[ ] Channel mapping

\- \[ ] Telemetry processing

\- \[ ] Failsafe implementation



\### v0.4.0 — Controller System



\- \[ ] Stick calibration

\- \[ ] Channel configuration

\- \[ ] Battery monitoring

\- \[ ] Model profiles

\- \[ ] Settings persistence

\- \[ ] Safety and arming logic



\### v1.0.0 — Final Prototype



\- \[ ] Custom controller enclosure

\- \[ ] PCB design

\- \[ ] Power management

\- \[ ] System reliability testing

\- \[ ] Flight testing



\## 9. Development History



\### December 6, 2026



\- Created STM32F407 project.

\- Configured 168 MHz system clock.

\- Implemented non-blocking LED chaser.



\### December 7, 2026



\- Connected Nextion Enhanced LCD.

\- Verified bidirectional UART communication.

\- Received 67-byte Nextion connection response.

\- Tested brightness and RGB565 graphics commands.

\- Developed initial Nextion GUI.

\- Successfully installed GUI using microSD.

\- Initialized Git repository.

\- Backed up project to private GitHub repository.



\## 10. License



Private development project. All rights reserved. Third-party components remain subject to their respective licenses.

### PS4 DualShock 4 Integration

- Replaced PS5 DualSense with PS4 DualShock 4.
- Built a custom 4-wire Micro USB cable.
- Verified USB Host operation with ID pin open.
- Added external 5V/2.5A power supply.
- Corrected active-low VBUS power switch control.
- Changed USB Host class from CDC to HID.
- Added non-boot HID gamepad support.
- Successfully completed USB enumeration.
- Successfully received raw PS4 HID reports.

