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

## 11. VIA-JSON maken (via.json)

VIA heeft een beschrijving van de controller nodig: de naam, de VID en PID, de matrix en een plaatje van de knoppen. Dit bestand wordt niet gecompileerd, het is alleen voor VIA.

1. Maak in de map `arcade_controller` een bestand `via.json`, naast `keyboard.json`. Niet in `keymaps/via`.
2. Neem de naam, de VID en de PID over uit `keyboard.json`. De VID en PID moeten precies hetzelfde zijn, anders koppelt VIA het bestand niet aan de controller.
3. Zet bij `matrix` het aantal rijen (4) en kolommen (8). Dit zijn getallen, dus zonder aanhalingstekens.
4. Zet bij `layouts` → `keymap` per rij een lijst met 8 knoppen. Elke knop is zijn plek als "rij,kolom", bijvoorbeeld `"0,0"` voor P1 Up.

Pinnen, chip, bootloader en features horen niet in `via.json`. Die zijn alleen voor het compileren.

Zo ziet `via.json` eruit:

```json
{
    "name": "Arcade Controller",
    "productId": "0x0001",
    "vendorId": "0x4450",
    "matrix": {
        "rows": 4,
        "cols": 8
    },
    "layouts": {
        "keymap": [
            ["0,0", "0,1", "0,2", "0,3", "0,4", "0,5", "0,6", "0,7"],
            ["1,0", "1,1", "1,2", "1,3", "1,4", "1,5", "1,6", "1,7"],
            ["2,0", "2,1", "2,2", "2,3", "2,4", "2,5", "2,6", "2,7"],
            ["3,0", "3,1", "3,2", "3,3", "3,4", "3,5", "3,6", "3,7"]
        ]
    }
}
```

## 12. Inladen in VIA

1. Flash de VIA-firmware: `arcade_controller_via.bin` (zie stap 8 en 9).
2. Open [usevia.app](https://usevia.app) in Chrome of Edge.
3. Ga naar **Settings** en zet **Show Design tab** aan.
4. Ga naar **Design**, klik op **Load** en kies `via.json`.
5. Ga naar **Configure**, klik op **Authorize device** en kies de Arcade Controller.
6. Je ziet nu een rooster van 4 × 8 knoppen. Klik op een knop en kies een andere toets. De controller slaat dat meteen op, zonder compileren of flashen.
7. Test in Kladblok of de nieuwe toets eruit komt.

**Let op:**

- VIA onthoudt `via.json` alleen in de browser waarin je hem hebt ingeladen. Op een andere pc of in een andere browser laad je hem opnieuw in.
- Krijg je de melding "could not find a V3 definition"? Dan is `via.json` niet ingeladen, of verschillen de VID en PID van die in `keyboard.json`.
- Komen er na het flashen nog oude toetsen uit? Zie stap 10.

## 13. Ledstrip (WS2812)

### Aansluiten

Haal eerst de 5V-voeding en de USB-kabel los. De ledstrip gaat op connector **J43**:

- Pin 1: **5V** (de kant met het witte hoekje op de print)
- Pin 2: **DIN** (data)
- Pin 3: **GND**

Let op:

- Sluit de kabel aan op de kant van de strip waar **DIN** staat. De pijltjes op de strip wijzen van de kabel af.
- Ga af op de tekst op de strip, niet op de kleur van de draden. Draai 5V en GND nooit om, dan kan de strip kapotgaan.
- De strip krijgt stroom van een aparte 5V-voeding op connector **J42**.

### Firmware

In `keymaps/via/rules.mk` staat een regel die de verlichting aanzet:

```
RGBLIGHT_ENABLE = yes
```

In `keymaps/via/config.h` staan de datapin en het aantal leds:

```c
#define WS2812_DI_PIN A8
#define RGBLIGHT_LED_COUNT 60
```

Heb je een strip met een ander aantal leds, pas dan `RGBLIGHT_LED_COUNT` aan. Compileer en flash daarna opnieuw met `-km via` (zie stap 8 en 9).

### Testen

1. Zet eerst de 5V-voeding aan.
2. Steek daarna de USB-kabel in, zonder SW1.
3. Alle leds worden rood. Dat is de standaardkleur van QMK.

### Werkt het niet?

- **Willekeurige kleuren of geen licht:** kijk of de kabel op DIN zit en niet op DOUT (de andere kant van de strip).
- **Strip blijft uit:** laat de 5V aan en steek de USB-kabel opnieuw in. De kleur wordt alleen bij het opstarten verstuurd.
- **Nog steeds uit:** meet op de strip tussen 5V en GND. Dat moet ongeveer 5 V zijn.

---

Gemaakt door: Fynn (installeren) en Daan Pronk (setup PCB en firmware)
