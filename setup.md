# Arcade controller: firmware (QMK en VIA)

De firmware staat in `firmware/qmk/arcade_controller`.

**Paden invullen:** overal waar `PAD-NAAR-REPO` staat, vul je de map in waar de repo op jouw pc staat. In QMK MSYS wordt `C:\` dan `/c/` en elke `\` wordt `/`. Voorbeeld: `C:\Users\daan\Documents\github` wordt `/c/Users/daan/Documents/github`.

De map `qmk_firmware` staat altijd in `C:\Users\<jouw-naam>\qmk_firmware`. In QMK MSYS is dat `~/qmk_firmware`.

## 1. Setup PCB

1. Steek de USB-kabel in een USB-adapter en meet de voltages. Zet de zwarte meetpen op pin 3 van J44 (GND). J44 is de connector met **ADC0** ernaast.
   - Pin 1 van J44: **3,3 V**
   - F1 (de gele zekering): ongeveer **5,2 V**
2. Houd de bootknop (SW1) ingedrukt en steek de USB-kabel in de computer. In Apparaatbeheer moet **STM32 BOOTLOADER** staan.

## 2. Installeren

1. Installeer [QMK MSYS](https://msys.qmk.fm) en open daarna **QMK MSYS** vanuit het startmenu.
2. Installeer QMK (eenmalig, duurt even). Beantwoord de vragen met `y`:
   ```
   qmk setup
   ```

### Drivers installeren

Zonder drivers herkent Windows de controller in bootloadermodus niet goed. In Apparaatbeheer staat hij dan bij **Other devices** met een geel uitroepteken (Code 28).

1. Download [QMK Toolbox](https://qmk.fm/toolbox) en installeer hem.
2. Open QMK Toolbox en klik op **Tools → Install Drivers** (Ctrl + N).
3. Klik op **Ja** als Windows vraagt of de app wijzigingen mag aanbrengen.
4. Wacht tot alle drivers zijn geïnstalleerd.
5. Haal de USB-kabel eruit, houd de bootknop (SW1) ingedrukt en steek de USB-kabel weer in de computer.
6. Ga naar Apparaatbeheer. **STM32 BOOTLOADER** staat nu bij **Universal Serial Bus devices** (niet bij Universal Serial Bus controllers).
7. In QMK Toolbox zie je ook een gele regel: `STM32 DFU device connected (WinUSB)`. Dan zijn de drivers goed geïnstalleerd.

## 3. Hoe de firmware is opgezet

> **Dit is al gedaan.** Alleen nodig als je helemaal opnieuw begint. Doe je het opnieuw en kopieer je de map, dan overschrijf je het werk in de repo.

In QMK MSYS:

```
qmk new-keyboard
```

Antwoorden op de vragen:

- Keyboard Name: `arcade_controller`
- Attribution: je GitHub-naam en je echte naam
- Pick Base Layout: `none of the above`
- Using a Development Board: `n`
- Microcontroller: `STM32F072`

QMK maakt dan de map `~/qmk_firmware/keyboards/arcade_controller` met `keyboard.json`, `keymaps/default/keymap.c` en `readme.md`. Die map is naar de repo gekopieerd:

```
cp -r ~/qmk_firmware/keyboards/arcade_controller "/c/PAD-NAAR-REPO/pcb-arcade-controls/firmware/qmk/"
```

Vanaf nu pas je de bestanden alleen aan in de repo-map.

## 4. keyboard.json

- Matrix: **4 rijen × 8 kolommen** (32 inputs).
- Pinnen:
  - Kolommen: A4, A5, A6, A7, B0, B1, B2, B10
  - Rijen: B11, B12, B13, B14
- `url` is ingevuld met de link naar de repo. Als `url` leeg is, keurt QMK het hele bestand af en krijg je de fout "No LAYOUTs defined".

## 5. keymap.c (zonder VIA)

In `keymaps/default/keymap.c` staan 32 inputs. Per input staat welke toets eruit komt. Om te testen gebruiken we A t/m Z en 1 t/m 6. Zo zie je in Kladblok meteen welke connector werkt.

Let op: `keymap.c` moet in de map `keymaps/default/` staan, niet los in `keymaps/`.

## 6. VIA-support

1. In de map `keymaps` staat een map `via`.
2. Daarin staat een kopie van `keymap.c` uit `default`.
3. In de map `via` staat ook een bestand `rules.mk` dat VIA aanzet:

```
VIA_ENABLE = yes
```

## 7. Eigen VID en PID

In `keyboard.json` bij `usb` heeft de controller een eigen VID en PID:

```
"pid": "0x0001",
"vid": "0x4450"
```

VIA herkent de controller aan deze twee nummers. Ze moeten precies hetzelfde zijn in de VIA-JSON.

## 8. Compileren

Dit doe je in **QMK MSYS**, niet in PowerShell. De regel kopieert de map uit de repo naar QMK en compileert hem daarna.

Zonder VIA:

```
cp -r "/c/PAD-NAAR-REPO/pcb-arcade-controls/firmware/qmk/arcade_controller" ~/qmk_firmware/keyboards/ && qmk compile -kb arcade_controller -km default
```

Met VIA (`-km` kiest welke map in `keymaps` wordt gebruikt):

```
cp -r "/c/PAD-NAAR-REPO/pcb-arcade-controls/firmware/qmk/arcade_controller" ~/qmk_firmware/keyboards/ && qmk compile -kb arcade_controller -km via
```

De firmware staat daarna in `C:\Users\<jouw-naam>\qmk_firmware\arcade_controller_via.bin` (of `arcade_controller_default.bin`).

## 9. Flashen

**Manier 1: QMK Toolbox**

1. Klik in QMK Toolbox op **Open** en kies het `.bin`-bestand uit `C:\Users\<jouw-naam>\qmk_firmware`. Check bij Local file of het juiste bestand staat.
2. Houd de bootknop (SW1) ingedrukt, steek de USB-kabel in en wacht op de gele regel `STM32 DFU device connected`.
3. Klik op **Flash** en wacht op **Flash complete**.
4. Haal de USB-kabel eruit en steek hem opnieuw in, zonder SW1.

**Manier 2: in QMK MSYS**

Doe eerst de `cp`-regel uit stap 8. `qmk flash` kopieert niets uit de repo, dus anders flash je een oude versie. Houd daarna de bootknop (SW1) ingedrukt, steek de USB-kabel in en typ:

```
qmk flash -kb arcade_controller -km via
```

## 10. Troubleshoot: de oude keymap blijft staan

**Probleem:** na het flashen komen nog de toetsen van de vorige firmware eruit.

**Oorzaak:** VIA slaat de keymap op in het geheugen van de chip. Flashen wist dat geheugen niet. VIA checkt met de bouwdatum van de firmware of het opgeslagen geheugen erbij hoort. Zijn de oude en de nieuwe firmware op dezelfde dag gebouwd, dan gebruikt hij de oude keymap.

**Oplossing:**

1. Haal de USB-kabel eruit.
2. Verbind de connector **P1 JOY, kolom 1** (matrix 0,0, linksboven) met een knopje of draadje en houd dat vast.
3. Steek de USB-kabel in. Het geheugen wordt gewist en de controller gaat in bootloadermodus.
4. Haal de USB-kabel eruit en steek hem opnieuw in, zonder iets ingedrukt. Nu laadt hij de keymap uit `keymap.c`.

---

Gemaakt door: Fynn (installeren) en Daan Pronk (setup PCB en firmware)
