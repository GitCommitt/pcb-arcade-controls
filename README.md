# README: pcb-arcade-controls

# Planning: 
**Periode:** November 2026 t/m januari 2027

---

### Sprint 0
* **Periode:** 16 nov t/m 20 nov 2026
* **Taken:** 
  * Onderzoek / start

### Sprint 1
* **Periode:** 23 nov t/m 4 dec 2026
* **Taken:** 
  * Stroomschema ontwerpen

### Sprint 2
* **Periode:** 7 dec t/m 18 dec 2026
* **Taken:** 
  * Printplaat ontwerpen
  * Printplaten bestellen

### Kerstvakantie
* **Periode:** 21 dec 2026 t/m 1 jan 2027
* **Status:** Geen sprint

### Sprint 3
* **Periode:** 4 jan t/m 15 jan 2027
* **Taken:** 
  * Firmware & software
  * Handleidingen & solderen

### Sprint 4
* **Periode:** 18 jan t/m 22 jan 2027
* **Taken:** 
  * Polishen
  * CGI's
    
## Onderzoek

Bij het onderzoek zijn we begonnen met de PDF lezen en belangerijke dingen opslaan. We hebben aan het begin van dit process een [video](https://www.youtube.com/watch?v=8WXpGTIbxlQ) gekeken hoe we het software tool KiCad moeten gebruiken in combinatie met de STM32F072CBT6 Microprocessor.

### Keuze pins

Daan en Bram zijn gaan onderzoeken welke pins er gebruikt kunnen worden op de processor en kijken hoe we uitkkomen met de aantal connecties die we hebben door de connectors. Samen zijn we er uit gekomen dat het handig is om een matrix te gebruiken voor de connector connections naar de processor. We waren in de [datasheet](https://www.lcsc.com/datasheet/C81720.pdf) gedoken. Hier ijn we op pagina 35 onder het kopje (Pinouts and pin descriptions) onder wij gebruiken de pin number (LQFP48). Heir hebben we de pins uitgezocht welke we kunnen gebruiken.

## Kicad

In Kicad zijn we begonnen bij het maken van een nieuwe file met de template [library](https://github.com/GitCommitt/pcb-arcade-controls/tree/main/library/scottokeebs-main/Extras/ScottoModules/STM32F072CBT6) van de repo [Scottokeebs](https://github.com/joe-scotto/scottokeebs). Daarna hebben we voor het maken van een 3d model de [library](https://github.com/GitCommitt/pcb-arcade-controls/tree/main/library/scottokeebs-main/Extras/ScottoKicad/symbols) toegevoed aan onze preferences. 14

## Pin Layout

Hieronder staan de pins die we gebruiken in het project. Hier hebben Daan en Fynn samen onderzocht.

### Matrix, Kolommen & Rijen
| Pin | Functie | MCU Pin |
| :--- | :--- | :--- |
| **14** | Col 0 | `PA4` |
| **15** | Col 1 | `PA5` |
| **16** | Col 2 | `PA6` |
| **17** | Col 3 | `PA7` |
| **18** | Col 4 | `PB0` |
| **19** | Col 5 | `PB1` |
| **20** | Col 6 | `PB2` |
| **21** | Col 7 | `PB10` |
| **22** | Row 0 | `PB11` |
| **25** | Row 1 | `PB12` |
| **26** | Row 2 | `PB13` |
| **27** | Row 3 | `PB14` |

### Power & GND
| Pin | Functie | MCU Pin |
| :--- | :--- | :--- |
| **1** | VBAT | `VBAT` |
| **9** | VDDA | `VDDA` |
| **24** | VDD1 | `VDD` |
| **36** | VDDIO2 | `VDDIO2` |
| **48** | VDD2 | `VDD` |
| **8** | GND | `VSSA` |
| **23** | GND | `VSS` |
| **35** | GND | `VSS` |
| **47** | GND | `VSS` |

### USB & Debugging
| Pin | Functie | MCU Pin |
| :--- | :--- | :--- |
| **32** | USB_D- | `PA11` |
| **33** | USB_D+ | `PA12` |
| **34** | A13 | `PA13` |
| **37** | A14 | `PA14` |

### Systeem & Overige I/O
| Pin | Functie | MCU Pin |
| :--- | :--- | :--- |
| **2** | C13 | `PC13` |
| **3** | C14 | `PC14` |
| **4** | C15 | `PC15` |
| **7** | NRST | `NRST` |
| **28** | B15 | `PB15` |
| **44** | BOOT0 | `BOOT0` |

### ADC-ingangen
| Pin | Functie | MCU Pin |
| :--- | :--- | :--- |
| **10** | ADC0 (J44) | `PA0` |
| **11** | ADC1 (J45) | `PA1` |
| **12** | ADC2 (J46) | `PA2` |
| **13** | ADC3 (J47) | `PA3` |

### LED
| Pin | Functie | MCU Pin |
| :--- | :--- | :--- |
| **29** | LED_DATA (J43) | `PA8` |

### Niet gebruikt (no-connect)
| Pin | MCU Pin |
| :--- | :--- |
| **5, 6** | `PF0`, `PF1` |
| **30, 31** | `PA9`, `PA10` |
| **38** | `PA15` |
| **39–43** | `PB3`–`PB7` |
| **45, 46** | `PB8`, `PB9` |

# Connector type

**PCB Connector**

Daan heeft voor de [JST-XH Female](https://nl.rs-online.com/web/p/pcb-headers/8201554) connectors gekozen als connectie type. Daan heeft deze keuze gemaakt aangezien deze type connector makkelijk is om te gebruiken en super gebruiksvriendelijk is. Ook was een reden dat Daan deze connectie type heeft gekozen dat deze connectors makkelijk op het bord passen en niet veel plek in beslag nemen op de printplaat. De andere connectie type die Daan als optie had waren de [Screw Terminals](https://www.amazon.nl/-/en/50pcs-Terminal-Connectors-Terminals-2-54mm/dp/B07BVF8MD1). Het voordeel bij deze connector was vooral dat hij universal is dus elke soort kabel kan gebruikt worden op deze connector. Daan heeft alleen niet voor deze connector gekozen om de volgende redenen. De connectors nemen veel plek in beslag op de printplaat en de connectors niet gebruiksvriendlijk aangezien je voor het veranderen van de kabel een schroevendraaier nodig heb.

**Kabel Connector**

We gaan voor de kabel connectors aan de pcb kant de [JST XH-2 Male](https://www.electrokit.com/en/batterisladd-jst-xh-2-pol-300mm) connectors gebruiken. Deze connectors passen perfect in de female connectors van de pcb. Als deze twee connectors zijn gekoppeld zijn ze moeilijk uit te halen en zullen ze dus niet uitvallen tijdens het gebruik. 

Aan de ardcade button kant van de kabel gaan we de [Quick-Connect](https://www.arcadewinkel.nl/en/wiring-connectors/connectors/quick-connector-2-8mm-110-inch-crimp-model-10pcs) connectors gebruiken aangezien deze makkelijk hot swapable zijn met de arcade buttons en dus ook heel gebruiksvriendelijk zijn voor de gebruikers als er word gewisseld van buttons.

De kabel die het uiteindelijk gaan worden zijn de [JST XH male / Quick-Connect Wires](https://www.amazon.nl/SJ-JX-Connectors-Controller-Accessories/dp/B08C2CLMJ5?th=1). Dit omdat deze het beste bij onze keuzes het beste passen en gaan werken in ons ontwerp.

## Matrix

Wij gaan een matrix gebruiken in ons prinplaat ontwerp, aangezien dit super handig en overzichtelijk is voor het pin gebruik van de pins op de processor. De matrix houd in dat de data en ground pins van de connectors worden samengevoegd zogeheten een matrix. Hierdoor hebben we inplaats van 24 pins maar 10 pins nodig. De verhouding van de matrix is 4 x 6 dat zijn dus 4 rows en 6 columns. Hierdoor hebben wij dus meer mogelijkheden om andere dingen toe te voegen zoals een led strip of andere componenten.


## Firmware Installeren (QMK)

De firmware staat in `firmware/qmk/arcade_controller`.

### Installeren

1. Installeer [QMK MSYS](https://msys.qmk.fm) en open daarna **QMK MSYS** vanuit het startmenu.

2. Installeer QMK (eenmalig, duurt even). Beantwoord vragen met `y`:
   ```
   qmk setup
   ```

Gemaakt door: Fynn

# Firmware arcade controller: QMK en VIA

## 1. Basisbestanden aanmaken

Open **QMK MSYS** (na `qmk setup`) en typ dit commando om een nieuw keyboard aan te maken:

```
qmk new-keyboard
```

QMK stelt daarna een paar vragen. Deze antwoorden heb ik gegeven:

- Keyboard Name: `arcade_controller`
- Attribution: je GitHub-naam en je echte naam
- Pick Base Layout: `none of the above`
- Using a Development Board: `n`
- Microcontroller: `STM32F072`

QMK maakt dan de map `C:\Users\daanp\qmk_firmware\keyboards\arcade_controller` aan met `keyboard.json`, `keymaps/default/keymap.c` en `readme.md`.

Daarna heb ik de map naar de repo gekopieerd (ook in QMK MSYS):

```
cp -r ~/qmk_firmware/keyboards/arcade_controller "/c/pad-naar-github-file/pcb-arcade-controls/pcb-arcade-controls/firmware/qmk/"
```

Vanaf nu pas je de bestanden alleen aan in de repo-map.

## 2. keyboard.json

- Matrix aangepast naar **4 rijen × 8 kolommen** (32 inputs).
- Pinnen ingesteld:
  - Kolommen: A4, A5, A6, A7, B0, B1, B2, B10
  - Rijen: B11, B12, B13, B14
- `url` ingevuld met de link naar de repo. Als `url` leeg is, keurt QMK het hele bestand af en krijg je de fout "No LAYOUTs defined".

## 3. keymap.c (zonder VIA)

In `keymaps/default/keymap.c` staan 32 inputs. Per input staat welke toets eruit komt. Om te testen gebruik ik A t/m Z en 1 t/m 6. Zo zie je in Kladblok meteen welke connector werkt.

Let op: `keymap.c` moet in de map `keymaps/default/` staan, niet los in `keymaps/`.

Dit is nog zonder VIA-support.

## 4. VIA-support

1. In de map `keymaps` heb ik een map `via` gemaakt.
2. `keymap.c` uit `default` heb ik gekopieerd naar `via`.
3. In de map `via` heb ik een bestand `rules.mk` gemaakt dat VIA aanzet:

```
VIA_ENABLE = yes
```

## 5. Eigen VID en PID

In `keyboard.json` bij `usb` heeft de controller een eigen VID en PID gekregen:

```
"pid": "0x0001",
"vid": "0x4450"
```

VIA herkent de controller aan deze twee nummers. Ze moeten straks precies hetzelfde zijn in de VIA-JSON.

## 6. Compileren

Dit doe je in **QMK MSYS**, niet in PowerShell. De regel kopieert de map uit de repo naar QMK en compileert hem daarna.

Zonder VIA:

```
cp -r "/c/pad-naar-github-file/firmware/qmk/arcade_controller" ~/qmk_firmware/keyboards/ && qmk compile -kb arcade_controller -km default
```

Met VIA gebruik ik `-km via` in plaats van `-km default`. `-km` kiest welke map in `keymaps` wordt gebruikt.

```
cp -r "/c/pad-naar-github-file//pcb-arcade-controls/firmware/qmk/arcade_controller" ~/qmk_firmware/keyboards/ && qmk compile -kb arcade_controller -km via
```

De firmware staat daarna in `C:\pad-naar-qmk-firmware\qmk_firmware\arcade_controller_via.bin` (of `arcade_controller_default.bin`).

## 7. Flashen

1. Klik in QMK Toolbox op **Open** en kies het `.bin`-bestand uit `C:\pad-naar-qmk-firmware\qmk_firmware`. Check bij Local file of het juiste bestand staat.
2. Houd SW1 ingedrukt, steek de USB-kabel in en wacht op de gele regel `STM32 DFU device connected`.
3. Klik op **Flash** en wacht op **Flash complete**.
4. Haal de USB-kabel eruit en steek hem opnieuw in, zonder SW1.

## 8. Troubleshoot: de oude keymap blijft staan

**Probleem:** na het flashen kwamen nog de toetsen van de vorige firmware eruit.

**Oorzaak:** VIA slaat de keymap op in het geheugen van de chip. Flashen wist dat geheugen niet. VIA checkt met de bouwdatum van de firmware of het opgeslagen geheugen erbij hoort. De oude en de nieuwe firmware waren op dezelfde dag gebouwd, dus hij gebruikte de oude keymap.

**Oplossing:**

1. Haal de USB-kabel eruit.
2. Verbind de connector **P1 JOY, kolom 1** (matrix 0,0, linksboven) met een knopje of draadje en houd dat vast.
3. Steek de USB-kabel in. Het geheugen wordt gewist en de controller gaat in bootloadermodus.
4. Haal de USB-kabel eruit en steek hem opnieuw in, zonder iets ingedrukt. Nu laadt hij de keymap uit `keymap.c`.

## 9. Nog te doen

- VIA-JSON maken met de naam, de VID en PID, de matrix van 4 × 8 en de layout. Daarna inladen op usevia.app via de Design-tab.

### Flashen

Houd de **BOOT-knop** ingedrukt, steek de USB-kabel in en voer uit:
```
qmk flash -kb arcade_controller -km via
```

Gemmaakt door: Daan Pronk
# Process

We zijn begonnen als een team met het bedenken van een strak plan om dit project zo goed en het soepelst mogelijk kan laten verlopen. We zijn eerst begonnen met de verdeling van de taken. In de PCB ontwerp periode zijn de volgende taken verdeelt. Fynn, Nathan en Kevin hebben de taken gekregen van het PCB ontwerp te creeren en dan ook gelijk in Kicad te verwerken. Daan en Bram hebben de taak gekregen om te kijken wat de beste opties zijn voor het gebruik van de pins. Hiermee word bedoeld van welke pins op de processor gebruikt worden voor data zodat het knoppen en joysticks goed gaan comminuceren met de processor. 

## Sprint 0 [↗️](https://github.com/GitCommitt/pcb-arcade-controls/tree/main/attachments/sprints/sprint-0)

### Doelen

...

### Aanpak
We hebben als eerst met het gehele team gekeken naar hoe het programma Kicad in elkaar zit en hoe we dit kunnen gaan gebruiken om de PCB uiteindelijk te kunnen ontwerpen. Er is ook een vergadering plaatsgevonden met het team waarbij we alles wat we hebben bij elkaar hebben gelegd om op die manier te meten waar we in het process staan. Wij hebben hiervoor ook ene duidelijke [planning](https://github.com/GitCommitt/pcb-arcade-controls/blob/main/README.md#planning) gemaakt voor wanneer welke taak afgerond moet zijn zodat we goed op schema blijven liggen. 

Samen met z'n allen is er een design ontworpen hoe het schema er op dit moment uit ziet ([Bekijk](https://github.com/GitCommitt/pcb-arcade-controls/blob/main/attachments/sprints/sprint-0/schema.png)). Hier zijn de PCB ontwerpers bezig geweest met het bouwen van de basis, dus er is op het schema te zien dat de benodigde connectors, processor, bootloaderknop en usb c port zijn toegevoegd. Later in het process/andere sprints zal er waarschijnlijk gebruik worden gemaakt van een matrix waardoor er nog meer connectors aangesloten kunnen worden en er daardoor meer controls zijn.

Het schema is ook al verwerkt in een visuele printplaat ontwerp ([Bekijk](https://github.com/GitCommitt/pcb-arcade-controls/blob/main/attachments/sprints/sprint-0/pcb.png)). Op dit ontwerp is te zien dat we 24 inputconnectoren gebruiken die we later gaan vervangen voor nieuwe connectors. Dat zijn de [JST-XH connectors](https://nl.rs-online.com/web/p/pcb-headers/8201554). Ook is er op de printplaat al nagedacht over hoe de printplaat gemonteerd kan worden aan een spelkast of ander iets. Hiervoor zijn 4 montagegaten van 10 mm gemaakt in de printplaat en worden waarschijnlijk later in het process smaller gemaakt zodat ze perfect bevestigd kunnen worden met een schroefjes. De processor, bootloaderknop en usb-c aansluiting zijn op dit ontwerp mogelijk op andere plekken dan ze op het eindproduct zouden zitten.

We hebben een presentatie gemaakt die deze sprint samenvat in 5 dia's ([Bekijk](https://github.com/GitCommitt/pcb-arcade-controls/blob/main/attachments/sprints/sprint-0/Presentatie%20sprint0.pptx)). Dit hebben we gepresenteerd en hebben we ook [feedback](https://github.com/GitCommitt/pcb-arcade-controls/blob/main/attachments/sprints/sprint-0/Resultaatfeedback%20presentative.txt) op gekregen en verwerkt.

## Sprint 1 [↗️](https://github.com/GitCommitt/pcb-arcade-controls/tree/main/attachments/sprints/sprint-1)

### Doelen [↗️](https://github.com/GitCommitt/pcb-arcade-controls/blob/main/attachments/sprints/sprint-1/Doel-sprint%201.docx)
Voor sprint 1 willen we ervoor zorgen dat we meer te weten komen hoe we moeten designen in kicad en hoe we alles kunnen toevoegen, zoals connectoren zoeken, processor importeren uit een bestaand project van andere. Ook moet er een begin gemaakt worden in kicad. De basis staat. Onder de basis valt uiteraard het ontwerpen van de pcb. 

De printplaat moet de volgende eisen hebben gehaald aan het einde van de week. De eerste eis is dat er een pcb moet staan die op maat is van de uiteindelijke printplaat. Hierdoor kunnen we zien hoeveel ruimte we hebben om te werken met de componenten die later worden toevoegt. De volgende eis is dat we de processor moeten vinden en die ook toevoegen in het project en uiteindelijk ook op die printplaat laat zetten. Hierbij hoort ook de bootknop, deze is cruciaal omdat door deze knop kunnen we firmware gaan zetten op de processor en het ook werkend kunnen laten maken. Ook moet de USB C port aanwezig zijn in het schematic en ook al op de printplaat fysiek zit. 

### Aanpak

Kevin is begonnen met het onderzoeken van hoe er samen in 1 KiCad bestand gewerkt kan worden zonder dat het elkaar constant over overschrijft. Dit is onderzocht en er kwam een stappenlijst uit. Het volgende is gedaan om dit probleem op te lossen: in KiCad is bij de voorkeuren git versie beheer ingeschakeld. Hierdoor overschrijven de bestanden niet meer waardoor er nu met meerdere personen aan 1 bestand gewerkt kan worden. Kevin heeft dit gedaan en werd hierbij geholpen door Daan, Nathan en Fynn.

Daan en Bram hebben ook het onderzoek gestart naar het kijken welke ADC connecties gebruikt kunnen worden van de processor voor de data en de ground connecties van de buttons ([Bekijk](https://github.com/GitCommitt/pcb-arcade-controls/blob/main/attachments/sprints/sprint-1/PINoutSchematic.txt)).

Het PCB ontwerp en de schematic worden nu aangepast en worden de temporary pins die nu gebruikt worden door de buttons opnieuw aan een pin gezet. Er word gewerkt aan het erin zetten van de processor op de pcb aangezien die nu niet word weergegeven bij de pcb. Nathan heeft de connectors toegevoegd en dus zijn de connectors die daadwerkelijk gebruikt gaan worden zichtbaar op de [pcb](https://github.com/GitCommitt/pcb-arcade-controls/blob/main/attachments/sprints/sprint-1/pcb.png). Hierdoor is er een beter zicht over hoe de pin lay-out eruit gaat zien en hoe de connectors op de pcb komen. [De pin layout](https://github.com/GitCommitt/pcb-arcade-controls/blob/main/attachments/sprints/sprint-1/PINoutSchematic.txt) is ook gecreerd waardoor er nu duidelijk gemaakt waar de pins heen gaan op de processor.

Kevin heeft de processor toegevoegd aan het [pcb design](https://github.com/GitCommitt/pcb-arcade-controls/blob/main/attachments/sprints/sprint-1/pcb-2.png) en deze is nu zichtbaar. De pins van de connectors moeten nog verbonden worden aan de processor alleen staat hij er voor nu wel alvast op de pcb en kunnen deze later aan elkaar verbonden worden voor een beter zicht op hoe de pcb gaat werken. De processor is uit de KiCad library gehaald en er was dus geen externe footprint voor nodig waardoor het ook makkelijker maakt voor op GitHub te zetten en samen te werken. 

Fynn heeft een nieuw [schematic](https://github.com/GitCommitt/pcb-arcade-controls/blob/main/attachments/sprints/sprint-1/schematic.png) gemaakt voor de connectors. Nu is er te vinden welke connectors bij welke column en row horen. hierdoor is het makkelijk te achterhalen welke connector waar heen moet. Ook zijn er nieuwe labels toegevoegd zoals player-1-button-1 etc etc. Ook is er toegevoegd in de [schematic](https://github.com/GitCommitt/pcb-arcade-controls/blob/main/attachments/sprints/sprint-1/schematic.png) welke diodes Fynn gebruikt voor de matrix. Op de prinplaat zijn ondertussen nieuwe [traces](https://github.com/GitCommitt/pcb-arcade-controls/blob/main/attachments/sprints/sprint-1/pcb-3.png) gelegd dat is op de fotos te zien van het 3d model.

Nathan heeft gewerkt aan het de gaten die in de printplaat komen. Hij is ervoor gaan zorgen dat hij bestel ready word. Hierdoor kunnen we uiteindelijk zelf de componenten gaan solderen aangezien het onnodig is om elke component erop te laten solderen door de fabriek. Alleen de capacitors en de MCU (processor) is blijven zitten aangezien deze componenten te klein zijn om die met de hand te solderen ([Bekijk](https://github.com/GitCommitt/pcb-arcade-controls/blob/main/attachments/sprints/sprint-1/pcb-holes.png)).

Kevin heeft de connecties van PA11 en PA12 die eerst MCU_D- en MCU_D+ waren nu veranderd naar USB_D- en USB_D+. Dit omdat dit overeenkomt met de USB C connector die we gebruiken op de printplaat. Dit is ook aangepast op het schematic [(Bekijk)](https://github.com/GitCommitt/pcb-arcade-controls/blob/main/attachments/sprints/sprint-1/schematic-usb_update.png). De traces van J3 naar U4 zijn beter geroute waardoor het nu er netter eruit ziet.

## Sprint 2 [↗️](https://github.com/GitCommitt/pcb-arcade-controls/tree/main/attachments/sprints/spint-2)

### Doelen

De doelen voor sprint 2 zijn de volgende dingen. We wilden het printlaat ontwerp afmaken waar we de huidige 3 weken mee bezig zijn geweest. OOk willen we ervoor zorgen dat we uiteindelijk het ontwerp van de printplaat ook kunnne bestelllen. 

### Aanpak

Fynn is begonnen met het maken van de ledstrip die er op gemonteerd moet gaan worden. Hij heeft dit opgezocht op internet. Fynn en Daan zijn hier over gaan denken en realiseren. Fynn realiseerde het ontwerp en ik bedacht wat het beste en het handigste is voor normaal gebruik. Daan geeft gekozen om een maximale wattag van 15 te gebruiken dat is dus, maximaal 5v en 3a alles daarboven reageert de printplaat niet goed op. Fynn heeft gekozen voor de aansluiting van de stroom voor de ledstrip een [screwterminal](https://www.123-3d.nl/123-3D-Screw-terminal-header-2-way-i4621.html). Dit sluit goed aan bij het idee van Daan. Daan heeft bedacht om een externe 5v 3a [adapter](https://www.action.com/nl-nl/p/3224684/sologic-wandlader-usb-a/) te gebruiken met aan de adapter een [USB A naar 2 kabels](https://www.amazon.com/dp/B0CHVM39WL?plpRedirect=mhFallback&ref=clp_cat_related_p_0). De 2 kabels die aan de usb a zitten zijn ground en power kabels die worden gemonteerd op de screwterminals die eerder zijn bedacht. We gebruiken voor de aansluiting van de ledstrip de zelfde soort aansluiting als bij de inputs van de printplaat arcade controls alleen dan met 3 pins (ground, power en data) de data trace die gaat naar de processor zodat de ledstrip aangestuurd kan worden ([bekijk](https://github.com/GitCommitt/pcb-arcade-controls/blob/main/attachments/sprints/spint-2/pcb.png)). 

Na het maken van de final touches hebben we nog 4 extra adc connectors toegevoegd aangezien dat in de eisen van het project is aangegeven. Hier heeft finn aan gewerkt ([bekijk](https://github.com/GitCommitt/pcb-arcade-controls/blob/main/attachments/sprints/spint-2/pcb.png)).

Daan en Fynn hebben de bestellijst bestel. Hiervoor moesten we veel finaciele zaken doen. We moesten alle facturen goed documenteren en doorsturen naar de financiele afdeling. Uiteindelijk is de bestellijst dit geworden [(Bekijk)](https://github.com/GitCommitt/pcb-arcade-controls/blob/main/attachments/Opdracht%20Files/Bestellijst%20arcade-controller.xlsx). 

Daan heeft ook een onderdelen lijst gemaakt van wat er nodig is op de printplaat en de knoppen [(Bekijk)](https://github.com/GitCommitt/pcb-arcade-controls/blob/main/attachments/Opdracht%20Files/Componenten%20PCB-bord.xlsx). Hierin is bij te houden welke componenten we gebruiken en wat voor soort dingen er in dit project plaatsvinden.

Iedereen is ook bezig met een verdieping software onderzoek maken wat we kunnen gaan gebruiken bij het programmeren en solderen van de printplaat. Daan en Nathan zijn begonnen over een onderzoek naar welke software wij het best kunnen gebruiken in onze situatie deze is te vinden in [Daan map](https://github.com/GitCommitt/pcb-arcade-controls/blob/main/attachments/team/daan) & [Nathan map](https://github.com/GitCommitt/pcb-arcade-controls/blob/main/attachments/team/nathan). Ook Fynn en Kevin zijn een onderzoek gestart naar welke libraries we het best kunnen gebruiken en hoe we het kunnen gebruiken deze zijn te vinden in [Fynn map](https://github.com/GitCommitt/pcb-arcade-controls/blob/main/attachments/team/fynn) & [Kevin map](https://github.com/GitCommitt/pcb-arcade-controls/blob/main/attachments/team/kevin). Bram is heeft een onderzoek gestart naar hoe je voor 2 player de printplaat kan laten werken en hoe je dit programmeert dit onderzoek is ook te vinden in [Bram map](https://github.com/GitCommitt/pcb-arcade-controls/tree/main/attachments/team/bram).


## Sprint 3 ↗️

### Doelen

In deze sprint zijn onze doelen om een planning te maken voor onze firmware voorbereiding. Het plan is dat iedereen volgens het examen beoordelingsdossier de delen maken die er worden gevraagd bij de examen beoordeling. Hiervoor gaat iedereen werken aan de volgende: Deel 2 - Leertraject en Smart-doelen. Tijdens de sprint word het logboek (readme) ook bijgewerkt.  Ook moet  de firmware geschreven worden.

### Aanpak

Daan heeft de printplaat gesoldeert en heeft hij ook test. Hij was werkend en hij heeft gelijk de genodigde drivers geinstalleerd voor op de printplaat. 

Daan is begonnen in WMK MSYS met het maken van een setup. In de terminal typ je (qmk new-keyboard). Als je die commando hebt ingevoerd dan gaat het programma de volgende vragen stellen. Keyboard Name: arcade_controller, Attribution: Maker, Pick Base Layout: none of the above, Using a Development Board?: n, Microcontroller: STM32F072. 
