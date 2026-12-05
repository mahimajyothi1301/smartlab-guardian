# SmartLab

Embedded C firmware for an **NXP LPC2148 (ARM7TDMI)** lab-light controller. It combines keypad login, RTC-based operating hours, RC5 infrared control, a 16x2 LCD, and an interrupt-driven emergency stop with a buzzer.

> **Project status:** Application sources and headers are provided. This is not yet a standalone, flash-ready project: device headers, startup code, linker configuration, board clock initialization, and delay implementations must be supplied by your board/toolchain project.

For the detailed engineering manual, see [SmartLab Project Reference](SmartLab_Project_Reference.docx), covering architecture, wiring, firmware behavior, integration, testing, troubleshooting, and maintenance.

## Features

- Password entry with masked digits, backspace, and clear.
- Live time and weekday display, with date and light status after login during operating hours.
- Two independently controlled light outputs using an RC5 remote.
- Automatic light shutoff outside configurable, same-day lab hours.
- Keypad menus for changing the RTC and operating hours after login.
- Emergency interrupt available before and after authentication.

## System block diagram

![SmartLab complete project block diagram](smartlab-block-diagram.jpg)

The standalone JPG is **2600 x 1920 pixels** and includes hardware interfaces, GPIO assignments, firmware modules, and RTC clock/backup connections.

Light commands are accepted only after login and during lab hours. The emergency interrupt switches both lights off and activates the buzzer regardless of login state. The P0.2 switch acknowledges the emergency; it is not the MCU reset pin.

This is a functional block diagram, not a wiring schematic. External load drivers, protection circuitry, and normal board power connections are not shown.

## Project structure

```text
smartlab\
  .clang-format             C formatting rules
  README.md                 Setup, wiring, operation, and limitations
  smartlab-block-diagram.jpg Complete project block diagram
  include\                  Public interfaces and hardware configuration
    bit_utils.h             Register bit and field helpers
    delay.h                 Required board-provided delay interface
    emergency.h             Light, buzzer, and emergency interfaces
    emergency_config.h      Output and emergency-switch pins
    keypad.h                Key scanning and numeric input interfaces
    keypad_config.h         Matrix keypad pins
    lab_hours.h             Shared operating-hour settings
    lcd.h                   LCD text, number, and glyph interfaces
    lcd_config.h            LCD commands and pins
    password.h              Login interface
    rc5.h                   IR decoder interface
    rc5_config.h            IR pin, timings, and command mapping
    rtc.h                   RTC access and display interfaces
    rtc_config.h            Clock assumptions and RTC control bits
    rtc_interrupts.h        RTC-edit interrupt and menu interfaces
    rtc_interrupt_config.h  RTC-edit pin and interrupt configuration
    types.h                 Target-specific numeric type aliases
  src\
    main.c                  Initialization and application control loop
    emergency.c             Light outputs, buzzer, and EINT0 handler
    keypad.c                Matrix scanning and numeric/password entry
    lab_hours.c             Defaults and operating-hour checks
    lcd.c                   HD44780-compatible 8-bit LCD driver
    password.c              Password validation and feedback
    rc5.c                   RC5 frame decoding and repeat suppression
    rtc.c                   RTC initialization, access, and display
    rtc_interrupts.c        EINT1 handler and configuration menus
```

## Hardware connections

Connections below match the current configuration headers. Verify your board schematic, voltage compatibility, pin multiplexing, and required pull-ups before powering the circuit.

| Component / signal | LPC2148 pin | Configuration |
| --- | --- | --- |
| LCD D0-D7 | P0.8-P0.15 | Consecutive 8-bit data bus |
| LCD RS | P0.16 | Low: instruction; high: data |
| LCD EN | P0.17 | Falling-edge data latch |
| LCD RW | P0.18 | Driven low for writes |
| IR receiver output | P0.20 | Active-low demodulated RC5 signal |
| Light 1 output | P0.21 | Active high |
| Light 2 output | P0.22 | Active high |
| Buzzer output | P0.23 | Active high |
| Emergency switch | P0.1 / EINT0 | Active-low, falling-edge interrupt |
| Acknowledgement switch | P0.2 | Active-low GPIO input; not the MCU reset pin |
| RTC-edit switch | P0.3 / EINT1 | Falling-edge interrupt |
| Keypad rows 0-3 | P1.16-P1.19 | Consecutive row outputs |
| Keypad columns 0-3 | P1.20-P1.23 | Consecutive active-low inputs |

The RTC configuration selects an external **32.768 kHz oscillator**. A suitable VBAT supply is needed to retain RTC operation while the main supply is absent.

The expected keypad layout is:

```text
1  2  3  A
4  5  6  B
7  8  9  C
*  0  #  D
```

## Build and board setup

1. Create an LPC2148 project in a compatible embedded toolchain. The interrupt handlers currently use Keil ARMCC-style `__irq` syntax; other compilers may require interrupt declaration and startup integration changes.
2. Add all nine `.c` files from `src\` to the project and add `include\` to its header search paths.
3. Supply the vendor `LPC214x.h` header, suitable startup/vector code, and the linker or scatter configuration for your board.
4. Configure the board clocks. The current assumptions in `include\rtc_config.h` are a 12 MHz oscillator, 60 MHz CPU clock, and 15 MHz peripheral clock. These macros do **not** configure the PLL or peripheral divider themselves.
5. Provide the delay functions declared in `include\delay.h`. The application uses `delay_us()` and `delay_ms()`; `delay_s()` is currently unused. Delays must be correctly calibrated and usable from interrupt context without relying on an interrupt tick that cannot run there.
6. Configure any remaining board-specific GPIO multiplexing and input pull-ups, including the keypad pins.
7. Build, program the device with your board's supported method, and perform the hardware checks below.

No IDE project, build script, or flashing command is currently included.

## Operation

### Login and light control

At startup, the lights and buzzer are switched off. The LCD shows the clock, weekday, and scrolling login prompt.

Press and release any keypad key to open password entry; this first key is **not** part of the password. The current demonstration password is **`9999`**, followed by `#`.

| Key | Password entry | Numeric menu entry |
| --- | --- | --- |
| `0`-`9` | Enter up to four masked digits | Append a decimal digit |
| `C` | Delete the last digit | Delete the last digit |
| `*` | Clear the entire password | No action |
| `#` | Submit | Confirm the number |

After login, IR light control is available only within lab hours. The defaults are **09:00 inclusive to 21:00 exclusive**. Outside this interval, both lights are forced off and remote commands are ignored.

Closing time does **not** log the user out. The same authenticated session becomes usable again when the clock is within lab hours.

### RC5 command mapping

These are decoded protocol command values, not necessarily the labels printed on a handset. Adjust `include\rc5_config.h` to match your remote.

| Command value | Action |
| --- | --- |
| `0` | Both lights off |
| `1` | Light 1 on |
| `2` | Light 1 off |
| `3` | Light 2 on |
| `4` | Light 2 off |
| `5` | Both lights on |

Repeated frames with the same address, command, and toggle bit are suppressed. The application currently accepts any decoded RC5 device address.

### RTC and lab-hour editing

After login, press the RTC-edit switch connected to EINT1. The interrupt records a request; the main loop runs the keypad menu.

The top-level menu offers `1` to edit the RTC, `2` to edit lab boundaries, and `3` to exit. RTC fields include hour, minute, second, weekday, date, month, and year. Weekdays use **Sunday = 0** through **Saturday = 6**, and the year editor accepts **2000-2099**.

Opening must be strictly before closing on the same day. Overnight schedules and equal opening/closing times are rejected. Lab-hour changes live in RAM and revert to defaults after reboot.

RTC initialization preserves an already-enabled external-clock RTC. Otherwise, it seeds **09:30:00, Sunday, 22 November 2026**; this is a fixed default, not the current date.

### Emergency handling

Pressing the emergency switch switches both lights off, activates the buzzer, and displays an emergency message. To acknowledge, release the emergency switch, then press and release the separate P0.2 acknowledgement switch.

The handler then silences the buzzer and resumes the interrupted code. The displayed `SYSTEM RESET` message is an acknowledgement message: it does **not** reboot the MCU, clear authentication, or erase lab-hour settings.

## Limitations

- The password is a fixed value in `src\password.c`, with no lockout or credential management. It is demonstration authentication, not production access control.
- Password and menu input are blocking. The current password reader has no inactivity timeout despite the retained timeout feedback path.
- The emergency handler blocks inside interrupt context and performs LCD operations there. It is not a latched hardware interlock; interrupted code resumes after acknowledgement.
- Date editing validates individual field ranges, not complete calendar dates or leap-year combinations. Weekday is edited separately.
- RTC fields are read individually rather than as an atomic snapshot, so a read can straddle a clock rollover.
- Numeric menu entry has no overflow protection, and IR idle waiting has no timeout for a stuck-low receiver.
- No automated test suite is included. Hardware behavior and timing require validation on the target board.

This firmware is a prototype and should not be relied on as a safety-rated emergency-stop system.

## Hardware verification checklist

- Confirm lights remain off before login and after incorrect passwords.
- Check digit masking, `C` backspace, `*` clear, and `#` submission.
- Verify all six IR commands during lab hours and no light activation outside them.
- Check the exact opening and closing minutes, including after editing the clock.
- Verify RTC-edit requests do not open menus before login.
- Exercise the emergency sequence both before and after login.
- Reboot to confirm lab-hour defaults return; separately check RTC retention with the intended backup supply.
- Verify LCD, keypad debounce, and IR timing with the actual board clocks and delay implementation.

## Code formatting

The project uses the checked-in `.clang-format` configuration. If `clang-format` is installed, check the C sources and headers from the project root using PowerShell:

```powershell
$files = Get-ChildItem -Path .\src\*.c, .\include\*.h
clang-format --dry-run --Werror --style=file $files.FullName
```
