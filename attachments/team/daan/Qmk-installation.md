## Installation firmware (QMK)

De firmware staat in `firmware/qmk/arcade_controller`.

### Installeren

1. Installeer [QMK MSYS](https://msys.qmk.fm) en open daarna **QMK MSYS** vanuit het startmenu.

2. Installeer QMK (eenmalig, duurt even). Beantwoord vragen met `y`:
   ```
   qmk setup
   ```

3. Haal de laatste versie van de repo binnen (in je repo-map):
   ```
   git pull
   ```

4. Kopieer de firmware naar QMK. Pas het pad aan naar waar jouw repo staat:
   ```
   cp -r "/c/PAD/NAAR/pcb-arcade-controls/firmware/qmk/arcade_controller" ~/qmk_firmware/keyboards/
   ```
   > In QMK MSYS schrijf je Windows-paden zo: `C:\School\...` wordt `/c/School/...`. Zet het pad tussen aanhalingstekens als er spaties in staan.

5. Compileer de firmware:
   ```
   qmk compile -kb arcade_controller -km via
   ```
   Gelukt als je onderaan `[OK]` ziet en er een `arcade_controller_via.bin` in je `qmk_firmware`-map staat.

### Flashen

Houd de **BOOT-knop** ingedrukt, steek de USB-kabel in en voer uit:
```
qmk flash -kb arcade_controller -km via