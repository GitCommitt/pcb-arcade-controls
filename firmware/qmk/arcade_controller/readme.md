# Arcade Controller (STM32F072CBT6)

QMK-firmware voor de universele arcade-controller van het Mediacollege-project `pcb-arcade-controls`.

* MCU: STM32F072CBT6, bootloader: ingebouwde STM32 DFU
* Matrix: 4 rijen x 8 kolommen = 32 inputs, diodes COL2ROW (anode aan kolom)
* LED-strip: WS2812 op PA8 (TIM1_CH1 + DMA), open-drain met 1k pull-up naar 5V (R4)
* Analoog: 4 ADC-ingangen op PA0-PA3 (J44-J47) als joystick-assen

## Pinindeling (uit de KiCad-PCB)

| Functie | Pins |
|---|---|
| Kolommen COL0-COL7 | A4, A5, A6, A7, B0, B1, B2, B10 |
| Rijen ROW0-ROW3 | B11, B12, B13, B14 |
| LED_DATA | A8 |
| ADC0-ADC3 | A0, A1, A2, A3 |

## Matrix

| | COL0 | COL1 | COL2 | COL3 | COL4 | COL5 | COL6 | COL7 |
|---|---|---|---|---|---|---|---|---|
| ROW0 | P1 Up | P1 Down | P1 Left | P1 Right | P1 Start | P1 Coin | P1 Extra 1 | P1 Extra 2 |
| ROW1 | P1 Btn 1 | P1 Btn 2 | P1 Btn 3 | P1 Btn 4 | P1 Btn 5 | P1 Btn 6 | P1 Btn 7 | P1 Btn 8 |
| ROW2 | P2 Up | P2 Down | P2 Left | P2 Right | P2 Start | P2 Coin | P2 Extra 1 | P2 Extra 2 |
| ROW3 | P2 Btn 1 | P2 Btn 2 | P2 Btn 3 | P2 Btn 4 | P2 Btn 5 | P2 Btn 6 | P2 Btn 7 | P2 Btn 8 |

## Lagen (default en via keymap)

* **Laag 0 BASE**: toetsenbord met MAME-standaardtoetsen. Speler 1: joystick = pijltjes, knop 1-6 = LCtrl, LAlt, Spatie, LShift, Z, X, Start = 1, Coin = 5.
* **Laag 1 GAMEPAD**: alle inputs worden USB-gamepadknoppen (JS_0 t/m JS_30). Aan/uit: houd P1 Extra 1 vast + P2 Extra 1.
* **Laag 2 FN** (houd P1 Extra 1 vast): P1-joystick = muis, P1-knoppen = muisklik en media, P1 Start/Coin = LED aan/uit en volgende effect, P2-rij = LED-kleur/verzadiging/helderheid, P1 Extra 2 = bootloader.

## Compileren en flashen

Kopieer deze map naar `qmk_firmware/keyboards/arcade_controller` en run in QMK MSYS:

    qmk compile -kb arcade_controller -km via
    qmk flash   -kb arcade_controller -km via

Bootloader openen:

* **Bootmagic**: houd **P1 Start** ingedrukt terwijl je de USB-kabel insteekt (wist ook de EEPROM).
* **Hardware**: houd de BOOT-knop (SW1) ingedrukt terwijl je de USB-kabel insteekt.
* **Keycode**: FN + P1 Extra 2 (`QK_BOOT`).

## VIA

Open usevia.app → Settings → zet "Show Design tab" aan → Design → laad `arcade_controller_via.json`.
