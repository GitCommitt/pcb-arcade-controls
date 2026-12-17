# Onderzoeksverslag firmware

**Meerdere spelers op een STM32 arcadecontroller**

- **Naam:** Bram Grippeling
- **Klas:** SD3C
- **Project:** PCBproject
- **Datum:** 14-12-2026

## Opdracht en afbakening

In dit onderzoek vergelijk ik mogelijke firmware-aanpakken voor het verwerken van invoer van meerdere spelers op een arcadecontroller met een STM32. De IDE en gebruikte libraries worden apart onderzocht; die onderwerpen vallen buiten mijn vergelijking.

Opdracht uit het keuzedeel: onderzoek minimaal drie softwareoplossingen, vergelijk deze en onderbouw je keuze. Vul de onderdelen hieronder aan met informatie en bronnen die je zelf hebt gecontroleerd.

## 1. Aanleiding en projectcontext

### Wat moet de arcadecontroller doen?

Hij moet hotswapable zijn en kunnen werken voor meerdere games

### Welke projectgegevens zijn belangrijk?

2 spelers, hotswapable en hij moet makkelijk te veranderen te zijn.

## 2. Onderzoeksvraag

### Hoofdvraag

Welke firmware-aanpak is het meest geschikt om de invoer van meerdere spelers betrouwbaar en met weinig vertraging te verwerken op de STM32-arcadecontroller?

### Deelvragen

1. Hoe kan de firmware bijhouden welke invoer bij welke speler hoort?
2. Hoe verwerkt de STM32 meerdere gelijktijdige knopindrukken?
3. Welke uitleesmethode past het best bij de eisen?
4. Hoe kan foutieve invoer door contactdender worden beperkt?
5. Hoe worden de gegevens naar het aangesloten apparaat gestuurd?

### Hoe kan de firmware bijhouden welke invoer bij welke speler hoort?

#### 1.1 Fysieke Zonering

Bij deze optie wordt de matrix opgedeeld in vaste rijen voor Speler 1 en Speler 2; zo worden bijvoorbeeld rij 1 tot en met 4 toegewezen aan Speler 1, en rij 5 tot en met 8 aan Speler 2. Het voordeel hiervan is dat de code relatief eenvoudig te schrijven en snel leesbaar is voor de microcontroller. Daarnaast kunnen er geen elektrische storingen (cross-player ghosting) ontstaan, omdat de signalen van beide spelers volledig gescheiden blijven. Daar staat tegenover dat deze methode veel minder flexibel is dan de andere opties, omdat vooraf vaststaat welke aansluitingen bij welke speler horen.

#### 1.2 Dynamische Mapping (Dynamic Mapping)

Bij deze methode wordt de koppeling bepaald via een keymap (opzoektabel) die wij zelf instellen in het geheugen van de chip. Hierbij leggen we bijvoorbeeld vast dat de knop op rij 2, kolom 4 gekoppeld is aan een specifieke actie. Dit maakt het hot-swappen van onderdelen veel flexibeler en overzichtelijker om in de software te verwerken. Het nadeel hiervan is dat er een aparte instelmodus (Learn Mode) nodig is en dat de gegevens in het interne Flash-geheugen van de chip moeten worden opgeslagen. Wanneer de indeling verandert, moet de configuratie op de chip opnieuw via deze Learn Mode worden ingesteld.

#### 1.3 USB Composite HID

Bij deze aanpak wordt gebruikgemaakt van twee aparte HID-interfaces voor de twee spelers, die via één USB-verbinding data naar de pc of console sturen. Het systeem herkent hierdoor twee afzonderlijke controllers (één per speler), wat de verwerking van de invoer bevordert en zorgt voor een snelle reactietijd zonder conflicten tussen de spelers. Het nadeel van deze optie is dat er een complexe USB-descriptor moet worden geschreven om dit goed in de firmware te kunnen configureren.

### 2. Hoe verwerkt de STM32 meerdere gelijktijdige knopindrukken?

#### 2.1 Bitmasking via Port Reading

Bij bitmasking wordt er, in plaats van 32 losse variabelen, gebruikgemaakt van één enkel 32-bits getal. Je kunt dit zien als 32 posities (bit 0 tot en met 31) binnen dat getal. Wanneer er een knop wordt ingedrukt, geeft de bijbehorende bit met een 1 of een 0 aan of deze is ingedrukt (pressed) of niet (not pressed). De voordelen hiervan zijn dat het erg zuinig omgaat met het beperkte werkgeheugen en dat de processor snelle vergelijkingen kan maken met behulp van bitwise-bewerkingen. Hierdoor ziet de chip direct welke knoppen zijn veranderd.

#### 2.2  Contactdender-filtering zonder vertaging(Eager Debouncing)

Bij eager debouncing registreert de chip direct de eerste knopindruk, waardoor er weinig tot geen vertraging zit in de reactie. De chip reageert dus meteen zodra het signaal verandert, waardoor je in het spel direct springt of aanvalt. De firmware wordt zo ingesteld dat hij verdere trillingen gedurende een specifieke tijd negeert. Deze tijd kan door de programmeur per knop worden ingesteld; knop A1 kan dus een andere debounce time hebben dan knop A2. Het voordeel hiervan is dat er nauwelijks sprake is van input lag en dat alle knoppen onafhankelijk van elkaar werken. Het nadeel is dat er per knop een aparte timer in een array moet worden bijgehouden, wat meer werkgeheugen kost en voor extra rekenwerk kan zorgen.

#### 2.3 NKRO USB HID Rapportage (Full N-Key Rollover)

In plaats van een standaard USB-toetsenbordprotocol gebruikt de firmware een Gamepad HID Report met een vaste bit-array. Elke knop heeft hierin zijn eigen vaste bitpositie binnen een USB-pakket, dat met een reactietijd van 1 ms wordt verstuurd. De voordelen hiervan zijn dat er geen ghosting of invoerverlies kan plaatsvinden omdat elke knop een eigen vaste plek heeft, en dat de vaste pakketgrootte zorgt voor een snelle reactietijd van maximaal 1 ms. Het nadeel is dat de opbouw in de USB-descriptor exact moet overeenkomen met de C-code; anders klopt de bitlengte niet en werken de knoppen verkeerd.

### 3. Welke uitleesmethode past het best bij de eisen?

#### 3.1 Directe register-uitlezing (IDR)

Deze methode past het beste bij onze hardware, omdat we werken met een 8×4 matrix met diodes die hierdoor zeer snel uitgelezen kan worden. Daarnaast sluit dit goed aan bij onze prestatie-eisen: de STM32F072 draait op 48 MHz en door direct het IDR-register uit te lezen — in plaats van 32 losse ReadPin-functies aan te roepen — haalt de microcontroller de volledige matrixstatus razendsnel binnen.

#### 3.2 Eager Debouncing

Deze techniek sluit goed aan bij de gewenste gebruikerservaring en de eisen van ons project, omdat er weinig tot geen input lag merkbaar is. Eager Debouncing geeft de eerste knopindruk namelijk direct door en negeert vervolgens eventuele contacttrillingen (bounces) binnen een ingestelde tijd die in de firmware voor de knoppen is vastgelegd.

#### 3.3 Dynamic Mapping + USB Composite HID

Dynamic Mapping past het beste bij onze hot-swappable eis. Doordat er diodes op onze PCB zitten, hoeven we ons geen zorgen te maken over ghosting. We kunnen de uint32\_t-bitmask hierdoor veilig koppelen aan een Dynamic Mapping-tabel, zodat gebruikers hun knoppen en joysticks heel gemakkelijk en vrij kunnen hot-swappen. Vervolgens worden de gescheiden invoerdata via USB Composite HID als twee losse controllers naar het besturingssysteem gestuurd.

### 4. Hoe kan foutieve invoer door contactdender worden beperkt?

#### 4.1 Eager Debouncing + cooldown

Eager Debouncing zorgt ervoor dat de reactie heel snel is en er weinig tot geen input lag optreedt, wat erg fijn is voor snelle arcadespellen. Bij elke knop kan een eigen instelling worden gekozen, en ook de afkoelperiode (cooldown period) kan per knop of connector worden aangepast. De voordelen zijn dat deze manier van contactdender-filtering erg snel werkt en dat elke connector afzonderlijk kan worden ingesteld. De nadelen daarentegen zijn dat er door de directe aanname van een indruk ook een foutieve invoer (misinput) kan ontstaan door elektrische ruis (noise), wat de chip dan als een echte druk registreert. Daarnaast vereist elke aanpasbare knop een eigen timer in het geheugen, wat extra werkgeheugen kost.

#### 4.2 Defer Debouncing

Defer Debouncing is een techniek waarbij de chip niet direct reageert als een knopstatus verandert, maar eerst wacht tot er een stabiel signaal is. Pas wanneer het signaal stabiel is geweest, past de firmware de knopstatus aan; hetzelfde geldt wanneer de knop weer wordt losgelaten. De voordelen van deze vorm van contactdender-filtering zijn dat het zeer betrouwbaar is en eenvoudig te implementeren, doordat je zelf de teller of wachttijd kunt instellen. Het nadeel is dat deze methode altijd een kleine vaste vertraging nodig heeft om contactdender weg te filteren.

#### 4.3 Vertical Counter

In plaats van 32 losse variabelen voor de connectoren te gebruiken, maakt een Vertical Counter gebruik van bitmasks en bitwise-bewerkingen. Hierdoor heb je maar één variabele nodig in plaats van 32 losse, die de firmware opslaat in een uint32\_t. Bij elke scan slaat de firmware de status op en pas na bijvoorbeeld 5 opeenvolgende stabiele scans wordt de definitieve knopstatus aangepast om verkeerde invoer te voorkomen. De voordelen hierbij zijn dat alle 32 connectoren tegelijkertijd op de chip worden verwerkt in plaats van 32 losse variabelen, en dat het heel snel en zuinig is met het RAM-geheugen. De nadelen zijn dat het complexere firmware vereist doordat er bitwise-operatoren moeten worden gebruikt, en dat het net zoals Defer Debouncing een vaste vertraging (delay time) heeft.

### 5. Hoe worden de gegevens naar het aangesloten apparaat gestuurd?

#### 5.1 USB HID Gamepad

De firmware verpakt de status van de knoppen en joysticks in datapakketjes van een paar bytes. Elke 1 ms vraagt de computer via een USB Interrupt IN-endpoint het nieuwste pakketje op. Dankzij de kristal-loze USB-functie van de STM32 zijn hier geen extra hardware-onderdelen voor vereist. De voordelen zijn dat het op vrijwel elk systeem Plug-and-Play werkt en dat er sprake is van lage, voorspelbare vertragingen. Het nadeel is dat de programmeur zelf een USB HID Report Descriptor moet opstellen, waarin staat welk bitje bij welke connector hoort.

#### 5.2 USB XInput-protocol (Xbox 360-emulatie)

De STM32 stuurt een specifiek 20-byte datapakket via een USB-endpoint in een vast formaat dat Microsoft gebruikt voor Xbox-controllers, waardoor Windows het pakketje direct herkent en kan uitlezen. Het voordeel is dat er directe ondersteuning is voor nieuwere pc-games en dat er een zeer stabiele USB-verbinding ontstaat. Het nadeel is dat deze methode erg beperkt is tot Windows, omdat het gebruikmaakt van Microsofts eigen datapakketten die andere besturingssystemen of consoles niet standaard kunnen lezen.

#### 5.3 USB HID Keyboard (NKRO toetsenbord-emulatie)

Wanneer je bij deze methode een knop indrukt, registreert de chip dit als een toetsaanslag (keystroke) van een toetsenbord. De STM32 stuurt vervolgens een toetsenbord-HID-rapport naar de computer, waardoor ook veel oudere arcadespellen gemakkelijk kunnen draaien. Het voordeel is dat het direct werkt in klassieke emulators, maar het nadeel is dat deze methode geen analoge assen kan uitlezen. Bovendien kun je in sommige moderne spellen niet met één toetsenbord twee losse spelers besturen (of juist niet één losse speler kiezen zonder conflict), waardoor de besturing voor twee spelers lastig in te stellen is.

## 3. Vergelijkingscriteria

Kies criteria die bij jouw project passen. Geef aan hoe je beoordeelt wat goed genoeg is en waar je die eis vandaan haalt.

| Criterium | Waarom belangrijk? | Gewicht (optioneel) |
| --- | --- | --- |
| Betrouwbaarheid | \[Wanneer telt invoer als betrouwbaar?] | \[1–5] |
| Reactiesnelheid | \[Welke vertraging is aanvaardbaar?] | \[1–5] |
| Gelijktijdige invoer | \[Hoeveel inputs/spelers tegelijk?] | \[1–5] |
| Uitbreidbaarheid | \[Moet later een speler/input toegevoegd kunnen worden?] | \[1–5] |
| Haalbaarheid op de STM32 | \[Welke grenzen/eisen zijn relevant?] | \[1–5] |

## 4. Onderzochte firmware-aanpakken

Beschrijf minimaal drie verschillende aanpakken. Mogelijke richtingen om te onderzoeken zijn periodiek uitlezen (polling), reageren op pinveranderingen (interrupts) en knoppen in een matrix uitlezen. Controleer eerst of elke aanpak past bij het schema en de STM32 op jouw PCB.

### Aanpak 1

#### Naam van de aanpak

\[Aanpak 1]

#### Hoe werkt deze aanpak?

\[Leg in eigen woorden uit hoe de firmware de spelersinvoer uitleest en verwerkt.]

#### Voordelen en nadelen voor dit project

\[Koppel je antwoord aan de criteria uit hoofdstuk 3.]

#### Bewijs uit bronnen of eigen proef

\[Noteer bevindingen, meetresultaten of voorbeelden en verwijs naar bronnummer.]

### Aanpak 2

#### Naam van de aanpak

\[Aanpak 2]

#### Hoe werkt deze aanpak?

\[Leg in eigen woorden uit hoe de firmware de spelersinvoer uitleest en verwerkt.]

#### Voordelen en nadelen voor dit project

\[Koppel je antwoord aan de criteria uit hoofdstuk 3.]

#### Bewijs uit bronnen of eigen proef

\[Noteer bevindingen, meetresultaten of voorbeelden en verwijs naar bronnummer.]

### Aanpak 3

#### Naam van de aanpak

\[Aanpak 3]

#### Hoe werkt deze aanpak?

\[Leg in eigen woorden uit hoe de firmware de spelersinvoer uitleest en verwerkt.]

#### Voordelen en nadelen voor dit project

\[Koppel je antwoord aan de criteria uit hoofdstuk 3.]

#### Bewijs uit bronnen of eigen proef

\[Noteer bevindingen, meetresultaten of voorbeelden en verwijs naar bronnummer.]

## 5. Vergelijking

Vat de bevindingen samen. Licht scores toe; een score zonder uitleg is geen onderbouwing.

| Criterium | Aanpak 1 | Aanpak 2 | Aanpak 3 |
| --- | --- | --- | --- |
| Betrouwbaarheid | \[score + korte toelichting] | \[score + korte toelichting] | \[score + korte toelichting] |
| Reactiesnelheid | \[score + korte toelichting] | \[score + korte toelichting] | \[score + korte toelichting] |
| Gelijktijdige invoer | \[score + korte toelichting] | \[score + korte toelichting] | \[score + korte toelichting] |
| Uitbreidbaarheid | \[score + korte toelichting] | \[score + korte toelichting] | \[score + korte toelichting] |
| Haalbaarheid op STM32 | \[score + korte toelichting] | \[score + korte toelichting] | \[score + korte toelichting] |

## 6. Conclusie en keuze

### Welke aanpak kies ik?

\[Noem de gekozen aanpak.]

### Waarom past deze aanpak het best?

\[Onderbouw met de belangrijkste criteria en onderzoeksresultaten. Verwijs naar bronnen of proefresultaten.]

### Welke nadelen of risico’s houd ik in de gaten?

\[Beschrijf beperkingen en hoe je die tijdens realisatie/testen controleert.]

### Wat moet nog worden uitgezocht?

\[Noteer open punten, bijvoorbeeld exacte STM32-mogelijkheden of interface-eisen.]

## Bronnenlijst

- Compuphase. (z.d.). Debouncing switches with vertical counters. Geraadpleegd op 15 december 2026, van compuphase.com
- Deskthority Wiki. (z.d.). Rollover, blocking and ghosting. Geraadpleegd op 15 december 2026, van deskthority.net
- Ganssle, J. (2008). A Guide to Debouncing [PDF]. The Ganssle Group. Geraadpleegd op 15 december 2026, van ganssle.com
- GP2040-CE. (z.d.-a). Hotkeys & SOCD Modes. Geraadpleegd op 15 december 2026, van gp2040-ce.info
- GP2040-CE. (z.d.-b). Settings & Polling Rate Documentation. Geraadpleegd op 15 december 2026, van gp2040-ce.info
- GP2040-CE. (z.d.-c). Usage & Input Modes (XInput, HID, Keyboard). Geraadpleegd op 15 december 2026, van gp2040-ce.info
- Microsoft. (2023). Descriptors on Composite USB Devices. Microsoft Learn. Geraadpleegd op 15 december 2026, van microsoft.com
- QMK Firmware. (z.d.-a). Debounce API & Debounce Types. Geraadpleegd op 15 december 2026, van qmk.fm
- QMK Firmware. (z.d.-b). Keymap Overview. Geraadpleegd op 15 december 2026, van qmk.fm
- QMK Firmware. (z.d.-c). N-Key Rollover (NKRO) Explanation. Geraadpleegd op 15 december 2026, van qmk.fm
- QMK Firmware. (z.d.-d). Understanding QMK: Matrix Scanning. Geraadpleegd op 15 december 2026, van qmk.fm
- STMicroelectronics. (2016). AN4061: EEPROM emulation in STM32F0xx microcontrollers [Application Note, PDF]. Geraadpleegd op 15 december 2026, van st.com
- STMicroelectronics. (2017). STM32F072C8 / STM32F072CB Datasheet: ARM-based 32-bit MCU [PDF]. Geraadpleegd op 15 december 2026, van st.com
- STMicroelectronics. (2017). RM0091: STM32F0x1/STM32F0x2/STM32F0x8 advanced ARM-based 32-bit MCUs Reference Manual [PDF]. Geraadpleegd op 15 december 2026, van st.com
- TinyUSB. (z.d.-a). HID Composite Device Example Documentation. Geraadpleegd op 15 december 2026, van tinyusb.org
- TinyUSB. (z.d.-b). TinyUSB Device Stack Documentation. Geraadpleegd op 15 december 2026, van tinyusb.org
- USB Implementers Forum. (2001). Device Class Definition for Human Interface Devices (HID) Version 1.11 [PDF]. Geraadpleegd op 15 december 2026, van usb.org
- USB Implementers Forum. (2023). HID Usage Tables for Universal Serial Bus (USB) Version 1.5 [PDF]. Geraadpleegd op 15 december 2026, van usb.org

> Invultip: vervang alle tekst tussen vierkante haken. Controleer de projectdetails met het schema en de opdracht voordat je je conclusie definitief maakt.
