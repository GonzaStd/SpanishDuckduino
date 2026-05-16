Rubber Ducky with Arduino Pro Micro (Spanish ES / LATAM)
========================================================

[![License: GPL v3](https://img.shields.io/badge/License-GPLv3-blue.svg)](https://www.gnu.org/licenses/gpl-3.0)

**Demonstration**

<video controls width="720">
  <source src="demonstration.webm" type="video/webm">
  Your browser does not support the video element. Download the demo: [demonstration.webm](demonstration.webm)
</video>

**Examples**
- Correct switch position: (`OS LAYOUT -> Spanish ES` & `SWITCH LAYOUT -> Spanish ES`)
<img src="OS-ES-layout_ducky-ES-layout.png" width=720 alt="Windows screenshot showing the correct symbols">

- Inorrect switch position (`OS LAYOUT -> Spanish ES` & `SWITCH LAYOUT -> Spanish LATAM`)
<img src="OS-ES-layout_ducky-LATAM-layout.png" width=720 alt="Windows screenshot showing the correct symbols">

**Overview**
- **Description:** A Rubber Ducky style HID injector implemented on an Arduino Pro Micro. Supports two Spanish keyboard layouts at runtime: Spanish (Spain) and Spanish (Latin America). Layout is chosen with a 3-position switch; a startup button cancels script execution.

**Features**
- **Runtime layouts:** Choose between `LAYOUT_ES` (Spain) and `LAYOUT_LATAM` (Latin America).
- **Simple wiring:** Uses three pins for layout selection and one pin for an execution-skip button.
- **UTF‑8 / Latin‑1:** Basic support for Spanish accents and common symbols.
- **Single-file sketch:** Main code is in `rubber-ducky.ino`.

**Required hardware**
- Arduino Pro Micro (ATmega32u4)
- 3-position switch (or SPDT with wiring described below)
- Momentary push button (for SKIP)
- Male Micro-USB to Male USB-A wire

**Wiring**

<img src="MicroDucky.jpg" width=300 alt="Arduino Pro Micro with a button and a switch">

- Layout switch:
  - Connect the switch common to Pro Micro pin `6` (configured as OUTPUT and driven LOW).
  - Connect one throw to Pro Micro pin `5` (INPUT_PULLUP) — selects Spanish (ES) when read LOW.
  - Connect the other throw to Pro Micro pin `7` (INPUT_PULLUP) — selects LATAM when read LOW.
  - When the switch connects common (pin `6`, LOW) to either throw (`5` or `7`), that input reads LOW and the corresponding layout is selected.
- Skip button:
  - One side to Pro Micro pin `3` (configured `INPUT_PULLUP`).
  - Other side to GND.
  - Hold pressed while plugging the board to the host to cancel script execution.

**How it works**
- On power-up the sketch reads pins `5` and `7` to choose the layout.
- Pin `6` is driven LOW to act as the common ground for the layout switch.
- If pin `3` (SKIP_BUTTON) is LOW at startup, the sketch exits without running the DuckyScript.
- The sketch parses a hardcoded DuckyScript `SCRIPT` (in `rubber-ducky.ino`) and types it using the HID-Project keyboard API.

- **Customize the script**
- Edit the `SCRIPT` string in `rubber-ducky.ino` to change the injected commands.
- Script commands supported: `STRING`, `DELAY`, `ENTER`, and modifier lines like `GUI r`, `CTRL ALT DEL`, etc.

**Dependencies & upload**
- Install the HID-Project library (NicoHood/HID) in the Arduino IDE libraries manager or clone into your `libraries/` folder.
- Select board: **Arduino Micro (5V, 16 MHz)** or appropriate Pro Micro variant.
- Upload via Arduino IDE as usual.

**Limitations & notes**
- Only two Spanish layouts are provided (ES and LATAM). Characters outside ASCII/Latin‑1 may not map correctly.
- The layout switch wiring relies on pin `6` being driven LOW — do not connect that pin to external 5V.
- If you need to change pin assignments or add a hardware indicator, edit rubber-ducky.ino.

**Acknowledgements**

- Uses HID-Project by NicoHood: https://github.com/NicoHood/HID — many keyboard layout constants and the HID API are from that project. Please review its license and give credit when reusing parts.
See `NOTICE` for full third-party attributions and license notes.

**License**
- This project is released under the GNU General Public License v3.0 (GPL-3.0-or-later). See LICENSE for full text.

**Disclaimer**
- This project is provided for proof-of-concept, testing, and educational purposes only. Use it only on systems you own or have explicit permission to test.
- Do not use this software to perform unauthorized access, intrusion, or malicious activities. The author is not responsible for misuse.
- Ensure you comply with all applicable local laws and organizational policies when using or modifying this project.