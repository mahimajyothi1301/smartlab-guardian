# SmartLab Guardian

![SmartLab Guardian — Secure and Automated Laboratory Control System](assets/title-image.jpeg)

**Intelligent Laboratory Access & Automated Light Control System using NXP LPC2148 (ARM7TDMI)**

**MCU:** NXP LPC2148 (ARM7TDMI-S) | **Language:** Embedded C | **Peripherals:** 16x2 LCD, 4x4 Keypad, On-Chip RTC, TSOP1738 IR (RC5), EINT0 & EINT1

## 1. Project Overview & Key Features

SmartLab Guardian is an embedded access-control and automated laboratory lighting management system built around the NXP LPC2148 ARM7 microcontroller. The system secures laboratory equipment and lighting by combining keypad password authentication, real-time clock (RTC) operating-hour enforcement, infrared (RC5) remote light switching, and hardware-interrupt-driven emergency shutdown.

- **Keypad Password Authentication:** 4-digit masked password entry via a 4x4 matrix keypad with instant verification feedback (`PWD MATCH` / `ACCESS GRANTED` or `PASSWORD FAILED` / `ACCESS DENIED`).
- **On-Chip Real-Time Clock (RTC):** Tracks hours, minutes, seconds, weekday, date, month, and year using an external 32.768 kHz crystal and VBAT backup supply.
- **Interactive RTC Editing (`EINT1`):** Dedicated external interrupt switch allows authorized users to update clock and calendar registers without reprogramming.
- **Configurable Laboratory Operating Hours:** Administrator menu to set opening and closing boundaries (default `09:00` to `21:00`). Lights automatically switch OFF and remote commands are blocked outside valid lab hours.
- **RC5 Infrared Remote Light Control:** Decodes TV remote RC5 frames via a TSOP1738 IR receiver to control Light 1, Light 2, both lights ON, or both lights OFF.
- **Hardware Emergency Stop (`EINT0`):** High-priority interrupt immediately shuts down all lights, activates the alarm buzzer, and locks the system until acknowledged/reset.

## 2. Hardware Connections & Pin Mapping

| Peripheral / Module | LPC2148 Pin(s) | Mode | Functional Description |
| --- | --- | --- | --- |
| 16x2 LCD Data Bus (D0–D7) | P0.8 – P0.15 | GPIO Output | 8-bit parallel data interface to HD44780 LCD |
| 16x2 LCD Control (RS, EN, RW) | P0.16, P0.17, P0.18 | GPIO Output | Register Select (RS), Enable (EN), Read/Write (RW) |
| 4x4 Matrix Keypad (Rows / Cols) | P1.16–P1.19 / P1.20–P1.23 | Out / In | Row scan outputs and column sense inputs |
| TSOP1738 IR Receiver | P0.20 | GPIO Input | Active-low RC5 infrared signal input |
| Emergency Stop Switch | P0.1 (EINT0) | Ext. Interrupt | Active-low immediate emergency shutdown trigger |
| Acknowledge / Reset Switch | P0.2 | GPIO Input | Active-low emergency acknowledgement / reset input |
| RTC-Edit Menu Switch | P0.3 (EINT1) | Ext. Interrupt | Active-low trigger to enter RTC & Lab Boundary menu |
| Light 1 & Light 2 Outputs | P0.21, P0.22 | GPIO Output | Active-high LED / relay control for Lab Lights 1 & 2 |
| Emergency Buzzer | P0.23 | GPIO Output | Active-high audible alarm during emergency stop |
| RTC Crystal & Battery | RTXC1/2, VBAT | RTC Dedicated | 32.768 kHz crystal oscillator and VBAT retention |

## 3. System Block Diagram

![SmartLab Guardian system block diagram](assets/system-block-diagram.jpeg)

*Figure 1: SmartLab Complete Project Block Diagram — LPC2148 Hardware Interfaces & Firmware Modules*

## 4. System Flowchart & Operational Workflow

![SmartLab Guardian system flowchart](assets/system-flowchart.jpeg)

*Figure 2: SmartLab Guardian System Flowchart*

1. **Initialization:** Configures system clocks (12 MHz crystal → 60 MHz CCLK, 15 MHz PCLK), 16x2 LCD, 4x4 keypad, on-chip RTC, IR receiver, and vectored interrupts (`EINT0`, `EINT1`).
2. **Authentication Gate:** Prompts for a 4-digit keypad password; grants dashboard access on match or displays an error and denies access on mismatch.
3. **Lab Hours Validation:** Continuously compares the current RTC time against configured opening and closing boundaries (default `09:00` – `21:00`).
4. **Remote Light Control & Interrupts:** Accepts RC5 commands to control Lights 1 and 2 only when authenticated and within lab hours. `EINT1` opens RTC/Boundary settings; `EINT0` triggers immediate emergency shutdown.

## 5. Login and Authentication

**Password Authentication:**

- If the entered password matches the predefined password, authentication is successful and the user can proceed to the laboratory dashboard.
- If the password does not match, the system displays a Password Failed message and denies access.

| 1. Enter Password Prompt | 2. Masked Keypad Entry | 3. Password Matched |
| --- | --- | --- |
| <img src="assets/enter-password.png" alt="Enter password prompt" width="250" height="81"> | <img src="assets/password-entry.png" alt="Masked keypad entry" width="250" height="81"> | <img src="assets/password-matched.png" alt="Password matched" width="250" height="81"> |
| (`ENTER PASSWORD:`) | (`ENTER PASSWORD: ****`) | (`PWD MATCH`) |

| 4. Access Granted | 5. Password Failed | 6. Access Denied |
| --- | --- | --- |
| <img src="assets/access-granted.png" alt="Access granted" width="250" height="81"> | <img src="assets/password-failed.png" alt="Password failed" width="250" height="81"> | <img src="assets/access-denied.png" alt="Access denied" width="250" height="81"> |
| (`ACCESS GRANTED`) | (`PASSWORD FAILED`) | (`ACCESS DENIED`) |

## 6. RTC Editing

Pressing the external interrupt switch (`EINT1`) after login opens the configuration menu. Selecting `1.EDIT RTC` displays all editable clock and calendar fields (`1.HR`, `2.MN`, `3.SC`, `4.D`, `5.DT`, `6.MO`, `7.YR`, `8.X`) so the administrator can update time and date values directly via the keypad.

| Live RTC & Lab Schedule | Configuration Menu | RTC Parameter Selection |
| --- | --- | --- |
| <img src="assets/rtc-lab-schedule.png" alt="Live RTC and lab schedule" width="250" height="81"> | <img src="assets/configuration-menu.png" alt="Configuration menu" width="250" height="81"> | <img src="assets/rtc-parameter-selection.png" alt="RTC parameter selection" width="250" height="81"> |
| (`RTC: 09:36:44 / LAB: 09:00-21:00`) | (`1.EDIT RTC 3.EXT / 2.LAB BOUNDARIES`) | (`1.HR 2.MN 3.SC 4.D / 5.DT 6.MO 7.YR 8.X`) |

| Exit RTC Edit Screen | Return to Live Dashboard |
| --- | --- |
| <img src="assets/exit-rtc-edit.png" alt="Exit RTC edit screen" width="250" height="81"> | <img src="assets/exit-edit-mode.png" alt="Return to live dashboard" width="250" height="81"> |
| (`EXIT RTC EDIT`) | (`EXIT EDIT MODE`) |

## 7. Laboratory Boundary Configuration

**Laboratory Boundary Configuration:** The administrator can configure the laboratory opening and closing times using the keypad. The system compares the current RTC time with the configured boundaries and permits light control only during valid laboratory operating hours.

| 1. Lab Boundaries Menu | 2. Boundary Exit Screen |
| --- | --- |
| <img src="assets/lab-boundaries-menu.png" alt="Lab boundaries menu" width="250" height="81"> | <img src="assets/exit-boundary.png" alt="Boundary exit screen" width="250" height="81"> |
| (`1.OPEN 2.CLOSE / 3.EXIT`) | (`EXIT BOUNDARY`) |

| 3. Auto Lights Shutdown | 4. Out-of-Hours Status |
| --- | --- |
| <img src="assets/lab-time-over-lights-off.png" alt="Automatic lights shutdown" width="250" height="81"> | <img src="assets/lab-time-over-status.png" alt="Out-of-hours status" width="250" height="81"> |
| (`LAB TIME OVER / LIGHTS TURNED OF`) | (`09:48:32 SUN / LAB TIME OVER`) |

## 8. Remote Access and Light Control

**Remote Access and Light Control:** The system uses a TSOP1738 infrared receiver to receive RC5 commands from a TV remote. The LPC2148 decodes the received commands and controls two independent light outputs. The user can:

- Switch ON Light 1.
- Switch ON Light 2.
- Switch ON both lights simultaneously.
- Switch OFF both lights simultaneously.

Remote control is permitted only after successful password authentication and during configured laboratory operating hours.

| 1. Light 1 ON | 2. Light 2 ON |
| --- | --- |
| <img src="assets/light-1-on.png" alt="Light 1 on" width="250" height="81"> | <img src="assets/light-2-on.png" alt="Light 2 on" width="250" height="81"> |
| (`22/11/2026 1:ON`) | (`22/11/2026 2:ON`) |

| 3. Both Lights ON | 4. Both Lights OFF |
| --- | --- |
| <img src="assets/both-lights-on.png" alt="Both lights on" width="250" height="81"> | <img src="assets/both-lights-off.png" alt="Both lights off" width="250" height="81"> |
| (`22/11/2026 12:ON`) | (`22/11/2026 12:FF`) |

## 9. Emergency Handling

Triggering the active-low Emergency Switch (`EINT0` on `P0.1`) immediately de-energizes both light outputs, activates the emergency buzzer (`P0.23`), and displays an alert on the LCD. Normal operation resumes only after releasing the emergency switch and pressing the Reset/Acknowledge switch (`P0.2`).

| 1. Emergency Stop Indication | 2. Emergency Reset / Acknowledgement |
| --- | --- |
| <img src="assets/emergency-stop.png" alt="Emergency stop indication" width="250" height="81"> | <img src="assets/system-reset.png" alt="Emergency reset acknowledgement" width="250" height="81"> |
| (`!EMERGENCY STOP! / PRESS RESET SW`) | (`SYSTEM RESET`) |

**LCD Light Status Indicator Legend:**

- `1:ON` — 1 means LED 1 ON (Light 1 ON)
- `2:ON` — 2 means LED 2 ON (Light 2 ON)
- `12:ON` — 12 ON means LED 1 ON and LED 2 ON (Both Light 1 and Light 2 ON)
- `12:FF` — 12 OFF means LED 1 OFF and LED 2 OFF (Both Light 1 and Light 2 OFF)

## 10. Advantages of the Proposed System

- **Enhanced Access Security:** Prevents unauthorized operation of sensitive laboratory equipment through 4-digit masked keypad password authentication.
- **Automated Energy Conservation:** Eliminates electricity wastage by automatically turning OFF all lights and blocking remote commands outside configured laboratory hours (`09:00` to `21:00`).
- **Deterministic Emergency Response:** Uses a dedicated vectored external interrupt (`EINT0`) to cut power to all outputs immediately and sound an alarm without waiting for main-loop polling.
- **Maintenance Without Reprogramming:** Allows administrators to update the on-chip RTC date, time, and lab operating boundaries in real time via `EINT1` and the keypad.
- **Convenient Contactless Control:** Enables authorized supervisors to toggle individual or combined loads from a distance using a standard RC5 infrared TV remote.

## 11. Real-World Applications

### Academic & Engineering Laboratories

Restricts laboratory equipment usage to scheduled college hours while protecting high-value instruments from unauthorized access.

### Research & Testing Facilities

Ensures controlled, time-bounded operation of sensitive test benches and provides instant hardware emergency shutdown during faults.

### Industrial Workshops & Server/Control Rooms

Enforces shift-based power governance with a dedicated hardware-interrupt emergency shutdown and audible alarm mechanism.

### Smart Campus & Classroom Automation

Automates lighting and appliance schedules across lecture halls and seminar rooms to significantly reduce institutional electricity costs.

## 12. Future Enhancements

- **Multi-Factor Authentication (RFID / Biometric):** Integrate an RFID reader or fingerprint module alongside the 4x4 matrix keypad to maintain individual user entry logs.
- **IoT Cloud Monitoring & Mobile Alerts:** Interface an ESP8266/ESP32 Wi-Fi or GSM module via UART to send real-time SMS or mobile app notifications during `EINT0` emergency stops or failed login attempts.
- **Non-Volatile EEPROM Configuration Storage:** Store custom passwords and modified lab opening/closing boundaries in external I2C EEPROM so settings persist even after a complete power cycle.
- **High-Power AC Load Switching:** Replace indicator LEDs with opto-isolated relay driver modules (`ULN2003` / `MOC3021`) to safely switch high-voltage AC lab equipment and heavy lighting banks.
- **Automated Occupancy & Environmental Sensing:** Add PIR motion sensors and temperature/smoke sensors to automatically switch off lights in empty rooms or trigger emergency shutdown during fire hazards.

## 13. Conclusion

SmartLab Guardian demonstrates a reliable, cost-effective, and scalable embedded control architecture built on the NXP LPC2148 (ARM7TDMI) microcontroller. By integrating keypad authentication, on-chip RTC schedule enforcement, RC5 infrared remote control, and vectored external interrupts (`EINT0` and `EINT1`), the system improves laboratory safety, prevents unauthorized equipment access, and significantly reduces energy wastage in modern institutional and industrial environments.
