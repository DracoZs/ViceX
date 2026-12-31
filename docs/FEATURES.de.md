# ViceX-Funktionen (2.2.3)

Alle Optionen im Menü von ViceX, Seite für Seite, mit ihrer Hilfezeile. Aus dem Menü selbst erstellt von `tools/dev/vicex-features.cpp`: nicht von Hand bearbeiten. Welche Optionen auf welchem Host geprüft sind, steht in [docs/v2/08-compatibility.md](v2/08-compatibility.md).

- **Suche** (Aktion): Tippe einen Teil eines Namens, um jede Option zu finden

## Spieler

- **Gottmodus** (an/aus): Du kannst nicht verletzt oder getötet werden
- **Nie gesucht** (an/aus): Löscht deine Fahndung, sobald du eine bekommst
- **Fahndungsstufe** (Auswahl): Links und rechts setzen sofort deine Sterne
- **Heilen und Panzerung** (Aktion): Stellt Gesundheit und Panzerung voll wieder her
- **Säubern** (Aktion): Entfernt Blut, Schmutz und Wasser von deiner Figur
- **Alles reparieren** (Aktion): Heilt dich, löscht deine Sterne, dreht dein Fahrzeug um und repariert es; K gibt ihm eine Taste

### Bewegung

- **Nie umfallen** (an/aus): Du bleibst stehen, wenn du getroffen oder umgestoßen wirst
- **Unbegrenzte Ausdauer** (an/aus): Sprinten, schwimmen und fahren ohne Ermüdung
- **Supersprung** (an/aus): Spring um ein Vielfaches höher
- **Schnell laufen** (an/aus): Zu Fuß schneller laufen
- **Schnell schwimmen** (an/aus): Schneller schwimmen
- **Unbegrenzte Luft** (an/aus): Bleib so lange unter Wasser, wie du willst
- **Flugmodus** (an/aus): Flieg in Blickrichtung, durch Wände. Leertaste oder X steigt, Strg oder B sinkt, Umschalt oder A ist schneller
- **Sprunghöhe** (Auswahl): Wie hoch dich der Supersprung wirft
- **Sprung nach vorn** (an/aus): Der Supersprung wirft dich so weit nach vorn wie nach oben, in Blickrichtung
- **Explosive Landung** (an/aus): Die Landung eines Supersprungs löst unter dir eine Explosion aus, je höher desto größer
- **Keine Schwerkraft** (an/aus): Du fällst nicht
- **Keine Kollision** (an/aus): Du gehst durch Wände, Fahrzeuge und Boden: mit Flugmodus nutzen
- **Luftsprung** (an/aus): Spring in der Luft erneut, um höher zu kommen
- **Größe** (Auswahl): Wie groß du bist, von winzig bis riesig
- **Haltung** (Auswahl): Wie du stehst; Auswählen übernimmt sie
- **Laufgeschwindigkeit** (Auswahl): Wie schnell du zu Fuß bist
- **In die Luft schleudern** (Aktion): Wirft dich hoch und nach vorn
- **Drinnen rennen** (an/aus): Deine Figur rennt in Gebäuden, in denen das Spiel dich gehen lässt

### Verteidigung

- **Unsichtbar** (an/aus): Deine Figur ist nicht zu sehen
- **Kugelsicher** (an/aus): Kugeln verletzen dich nicht
- **Feuerfest** (an/aus): Feuer verletzt dich nicht
- **Explosionssicher** (an/aus): Explosionen verletzen dich nicht
- **Kein Sturz- oder Unfallschaden** (an/aus): Stürze und Unfälle verletzen dich nicht
- **Nahkampfsicher** (an/aus): Schläge und Nahkampfwaffen verletzen dich nicht
- **Schnelle Regeneration** (an/aus): Deine Gesundheit füllt sich kurz nach einer Verletzung von selbst auf
- **Werte voll halten** (an/aus): Deine Werte werden zweimal pro Sekunde aufgefüllt
- **Max. Gesundheit** (Auswahl): Die höchste Gesundheit, auf die du geheilt wirst; Auswählen wendet an
- **Unbegrenzte Spezialfähigkeit** (an/aus): Deine Spezialfähigkeit bleibt geladen
- **Zurück zum Sterbeort** (an/aus): Stirbst du außerhalb einer Mission, kommst du zurück an die Stelle, sobald du wieder stehst
- **Explosiver Nahkampf** (an/aus): Schläge und Tritte explodieren beim Treffer
- **Deckkraft** (Auswahl): Wie durchsichtig du bist
- **Dich einfrieren** (an/aus): Du kannst dich nicht vom Fleck bewegen
- **Alle Werte auffüllen** (Aktion): Alle Werte des Spiels (Gesundheit, Panzerung usw.) wieder voll
- **Spezialfähigkeit nutzen** (Aktion): Startet jetzt deine Spezialfähigkeit
- **Fokus auffüllen** (Aktion): Füllt jetzt die Fokusanzeige (Zeitlupe beim Zielen)

### Geld

- **Geld hinzufügen** (Auswahl): Wähl einen Betrag und dann Auswählen, um ihn hinzuzufügen
- **Geld auf die Bank einzahlen** (Auswahl): Pick an amount, then Select bis add it bis the bank account
- **Bargeld festlegen** (Aktion): Gib einen Betrag ein: dein Bargeld ist dann genau so hoch (höchstens 20.000 $)
- **Bankguthaben festlegen** (Aktion): Gib einen Betrag ein: dein Konto steigt per Einzahlung bis dahin. Senken geht nicht: das Spiel bucht nur ab, wenn du Geld ausgibst
- **Bargeld sperren** (an/aus): Das Bargeld in deiner Geldbörse bleibt wie jetzt: Ausgegebenes kommt zurück
- **Bankguthaben sperren** (an/aus): Dein Kontostand bleibt: Ausgegebenes wird per Einzahlung zurückgezahlt

### Körper und Kleidung

- **Statur** (Auswahl): Die Statur deiner Figur, ohne Fitnessstudio; bleibt in deinen Einstellungen (Wie im Spiel: ViceX ändert sie nicht mehr)
- **Zufälliges Outfit** (Aktion): Ein zufälliges Outfit des Spiels für die Figur, die du spielst
- **Jasons Outfits** (Auswahl): Zieht eines von Jasons Outfits an; Auswählen wendet es an
- **Lucias Outfits** (Auswahl): Zieht eines von Lucias Outfits an; Auswählen wendet es an
- **Andere Outfits** (Auswahl): Outfits für alle; Auswählen wendet es an (nicht alle passen zu deiner Figur)
- **Spielen als** (Auswahl): Du wirst jemand anderes; deine Figur wartet, versteckt und unverletzt (kehre vor dem Speichern zurück). Auswählen führt es aus
- **Spielen als, nach Namen** (Aktion): Gib den Modellnamen einer Person oder ihren Schlüssel 0x... ein, um als sie zu spielen
- **Zurück zu deiner Figur** (Aktion): Du bist wieder du selbst, dort, wo du gerade bist
- **Figur wechseln** (Aktion): Du spielst die andere Hauptfigur, die zu dir kommt; ein Spielstand behält sie bei, also wechsle vorher zurück

#### Kleiderschrank

- **Kleidungsart** (Auswahl): Welche Art Teil „Teile“ auflistet, aus dem Kleidungskatalog des Spiels
- **Teile** (Auswahl): Jedes Teil dieser Art, das deiner Figur passt, mit seinem Namen im Spiel; Auswählen zieht es an
- **Gerade an** (Auswahl): Die Katalogteile, die du trägst; Auswählen zieht eins aus
- **Wen anziehen** (Auswahl): Auf wen diese Seite wirkt: dich oder die unter Welt > Eine Person gewählte Person
- **Outfit-Platz** (Auswahl): Die zehn Plätze für Outfits: die Optionen darunter nutzen den gewählten
- **Gespeichertes Outfit anziehen** (Aktion): Zieht Stück für Stück das Outfit vom oben gewählten Platz an
- **Dieses Outfit speichern** (Aktion): Behält alle getragenen Katalogteile am oben gewählten Platz
- **Dieses Outfit löschen** (Aktion): Vergisst das Outfit am oben gewählten Platz
- **Aussehen übernehmen** (Aktion): Du ziehst an, was die gewählte (oder anvisierte) Person trägt, sofern es deinem Körper passt
- **Dieses Outfit benennen** (Aktion): Gibt dem Outfit im oben gewählten Platz einen Namen; leer entfernt ihn

### Animationen

- **Wer es macht** (Auswahl): Du, die gewählte (oder anvisierte) Person oder alle zu Fuß in deiner Nähe
- **Sitzen** (Auswahl): Deine Figur setzt sich so hin, wo sie steht; Auswählen startet es
- **Stehen** (Auswahl): Was deine Figur im Stehen tut; Auswählen startet es
- **Lehnen** (Auswahl): Deine Figur lehnt sich so an; Auswählen startet es
- **Knien** (Auswahl): Was deine Figur im Knien tut; Auswählen startet es
- **Zufällige Animation** (Aktion): Irgendeine von oben
- **Die letzte noch einmal** (Aktion): Startet die letzte Animation erneut
- **Animation nach Name** (Aktion): Gib den Namen eines Szenarios des Spiels ein (etwa STAND_SMOKE)
- **Animation beenden** (Aktion): Du steuerst deine Figur wieder (Weggehen beendet es auch)

### Gegenstände

- **Art des Gegenstands** (Auswahl): Welche Gegenstände die Liste darunter zeigt, aus dem Katalog des Spiels
- **Gegenstand** (Auswahl): Alle Gegenstände dieser Art mit ihrem Namen im Spiel; Auswählen gibt dir einen

### Training

- **Jasons Kraft** (Auswahl): Auswählen setzt es in der Story, wie das Training im Spiel; der Körper ändert sich nach Speichern und Laden
- **Jasons Ausdauer** (Auswahl): Auswählen setzt es in der Story, wie das Training im Spiel; der Körper ändert sich nach Speichern und Laden
- **Jasons Konzentration** (Auswahl): Auswählen setzt es in der Story, wie das Training im Spiel; der Körper ändert sich nach Speichern und Laden
- **Lucias Kraft** (Auswahl): Auswählen setzt es in der Story, wie das Training im Spiel; der Körper ändert sich nach Speichern und Laden
- **Lucias Ausdauer** (Auswahl): Auswählen setzt es in der Story, wie das Training im Spiel; der Körper ändert sich nach Speichern und Laden
- **Lucias Konzentration** (Auswahl): Auswählen setzt es in der Story, wie das Training im Spiel; der Körper ändert sich nach Speichern und Laden
- **Stufen lesen** (Aktion): Markiert in den Zeilen oben die jetzige Stufe

### Kriminalprofil

- **Stufe** (Auswahl): Die Stufe deiner Figur, wie das Profil des Spiels sie zeigt; Auswählen setzt sie (sichere zuerst deinen Spielstand)
- **Stufe halten** (an/aus): Deine Stufe bleibt, wie sie ist oder wie du sie wählst, egal was du tust
- **Profil anzeigen** (an/aus): Deine Stufe und Verbrechensstatistiken auf dem Bildschirm, aus dem Spiel gelesen
- **Strafregister löschen** (Aktion): Jede Verbrechensstatistik auf 0 (sichere zuerst deinen Spielstand)
- **Strafregister einfrieren** (an/aus): Deine Verbrechensstatistik bleibt, wie sie ist, egal was du tust
- **Änderungen rückgängig** (Aktion): Deine Stufe und alle Verbrechensstatistiken wie von ViceX zuerst gelesen, keine eingefroren

## Fahrzeuge

- **Reparieren** (Aktion): Repariert Karosserie und Motor deines Fahrzeugs
- **Aufrichten** (Aktion): Stellt dein Fahrzeug wieder auf die Räder
- **Waschen** (Aktion): Entfernt Schmutz von deinem Fahrzeug
- **Ohne Schlüssel** (Aktion): Entriegelt das Fahrzeug und schaltet die Wegfahrsperre aus: es startet ohne geklonten Schlüssel
- **Unbegrenztes Nitro** (an/aus): Das Fahrzeug behält volles Nitro (Autos mit Nitro)

### Fahrzeug spawnen

- **Mit maximaler Leistung spawnen** (an/aus): Neue Fahrzeuge haben die besten Upgrades
- **Drinnen spawnen** (an/aus): Setzt dich ans Steuer jedes gespawnten Fahrzeugs (aus: es steht vor dir)
- **Zufälliges Fahrzeug** (Aktion): Irgendein Modell aus den Listen unten
- **Nach Namen erzeugen** (Aktion): Gib den Modellnamen eines Fahrzeugs ein (wie in vehicles.txt) oder seinen Schlüssel als 0x..., um es zu erzeugen
- **Höchstzahl erzeugter Fahrzeuge** (Auswahl): Bei mehr verschwinden die zuerst erzeugten (nie das, in dem du sitzt)
- **Vorheriges entfernen** (an/aus): Ein neues Fahrzeug entfernt das vorherige (außer du sitzt darin)
- **Alle erzeugten löschen** (Aktion): Jedes Fahrzeug, das ViceX in dieser Sitzung erzeugt hat, verschwindet (nicht deins)

### Gespeicherte Fahrzeuge

- **Garagenplatz** (Auswahl): Die zehn Plätze für Fahrzeuge: Die Optionen darunter gelten für den gewählten
- **Gespeichertes Fahrzeug erschaffen** (Aktion): Das Fahrzeug vom oben gewählten Platz, mit seinen Teilen und Farben
- **Dieses Fahrzeug speichern** (Aktion): Speichert Modell und Teile deines Fahrzeugs auf dem oben gewählten Platz
- **Diesen Platz leeren** (Aktion): Vergisst das Fahrzeug auf dem oben gewählten Platz
- **Dieses Fahrzeug benennen** (Aktion): Gibt dem Fahrzeug im oben gewählten Platz einen Namen; leer entfernt ihn

### Anpassen

- **Lackierung** (Auswahl): Links und rechts lackieren dein Fahrzeug sofort um
- **Neonlichter** (Auswahl): Links und rechts ändern sofort die Unterbodenbeleuchtung
- **Kennzeichen** (Auswahl): Links und rechts ändern sofort den Kennzeichentext
- **Regenbogenlack** (an/aus): Dein Fahrzeug wechselt durch alle Farben
- **Polizeisirene** (Auswahl): Eine Polizeisirene, Licht und Ton, am Fahrzeug, in dem du sitzt: die Hupe schaltet sie
- **Immer sauber** (an/aus): Das Fahrzeug, in dem du sitzt, bleibt sauber
- **Verdrecken** (Aktion): Bedeckt das Fahrzeug, in dem du sitzt, mit Dreck
- **Licht** (Auswahl): Das Licht deines Fahrzeugs; Auswählen wendet an
- **Türen** (Auswahl): Öffnet oder schließt die Türen; Auswählen wendet an
- **Blinker** (Auswahl): Die Blinker deines Fahrzeugs; Auswählen wendet an
- **Lackierung** (Auswahl): Das Lackdesign deines Fahrzeugs, wenn es welche hat; Auswählen wendet es an
- **Extras** (Auswahl): Die Extras deines Fahrzeugs (Dach, Bügel, Spoiler...); Auswählen schaltet eines oder alle um

### Leistung

- **Drift-Modus** (an/aus): Reifen verlieren Grip, das Auto rutscht durch Kurven
- **Hupen-Boost** (an/aus): Halt die Hupe gedrückt, um zu beschleunigen
- **Maximale Leistung** (Aktion): Baut den besten Motor, Bremsen, Getriebe und Turbo ein
- **Schub** (Aktion): Ein schneller Schub nach vorn
- **Nitro auffüllen** (Aktion): Füllt das Nitro deines Fahrzeugs (Autos mit Nitro)
- **Motorleistung** (Auswahl): Wie viel stärker der Motor jedes Fahrzeugs ist, das du fährst
- **Höchstgeschwindigkeit erhöht** (Auswahl): Wie viel schneller jedes Fahrzeug fahren kann, das du fährst
- **Bodenhaftung** (Auswahl): Drückt dein Fahrzeug auf die Straße, je schneller desto mehr (keine Boote oder Flugzeuge)
- **Fahrzeugsprung** (Auswahl): Dein Fahrzeug springt so hoch und behält sein Tempo; Auswählen springt
- **Auto-Reparatur** (an/aus): Motor, Karosserie und Tank bleiben heil
- **Bremskraft** (Auswahl): Wie stark dein Fahrzeug bremst, solange du die Bremse hältst
- **Beschleunigungstimer** (an/aus): Auf dem Bildschirm: 0-100, 0-200, 400 m, Höchsttempo und Bremsweg aus 100, bei jedem Start aus dem Stand
- **Sprungmesser** (an/aus): Flugzeit, Weite und Höhe jedes Sprungs, bei der Landung

### Sicherheit & Assistenz

- **Unzerstörbares Fahrzeug** (an/aus): Dein Fahrzeug nimmt keinen Schaden
- **Kugelsichere Reifen** (an/aus): Deine Reifen können nicht platzen
- **Sicherheitsgurt** (an/aus): Du fliegst bei Unfällen nicht durch die Scheibe
- **Auf dem Motorrad bleiben** (an/aus): Du fällst bei Unfällen nicht vom Motorrad
- **Reifen reparieren** (Aktion): Repariert alle Reifen deines Fahrzeugs
- **Autopilot zum Wegpunkt** (Aktion): Das Fahrzeug, in dem du sitzt, fährt selbst zum Wegpunkt der Karte
- **Autopilot stoppen** (Aktion): Du übernimmst wieder das Steuer
- **Herumfahren** (Aktion): Dein Fahrzeug fährt endlos selbst durch die Stadt; Autopilot stoppen beendet es
- **Autopilot-Tempo** (Auswahl): Wie schnell Autopilot und Herumfahren fahren
- **Fahrstil** (Auswahl): Wie Autopilot und Herumfahren fahren
- **Kein Fahrzeugschaden** (an/aus): Dein Fahrzeug verbeult nicht, Lichter brechen nicht, es brennt nicht
- **Fahrzeug ohne Schwerkraft** (an/aus): Dein Fahrzeug fällt nicht
- **Tempomat** (an/aus): Lass das Gas los und das Fahrzeug hält dieses Tempo, bis du bremst
- **Geschwindigkeitsbegrenzer** (Auswahl): Dein Fahrzeug fährt nie schneller als das

### Besitz

- **Fahrzeug löschen** (Aktion): Entfernt das Fahrzeug, in dem du sitzt
- **Zu meinem machen** (Aktion): Das Fahrzeug, in dem du sitzt, wird dein Auto im Spielstand; dein aktuelles Auto kommt auf einen freien Garagenplatz, du brauchst also einen (sichere zuerst deinen Spielstand)
- **Tracker entfernen** (Aktion): Entfernt alle Tracker von deinem Fahrzeug, auch die fortgeschrittenen, und sagt dir, ob einer dran war
- **Türen deines letzten Fahrzeugs** (Auswahl): Sperrt oder entsperrt dein Fahrzeug von überall; Auswählen wendet an
- **Letztes Fahrzeug holen** (Aktion): Dein letztes Fahrzeug, vor dir
- **Zuletzt erzeugtes löschen** (Aktion): Entfernt das zuletzt erzeugte Fahrzeug, wo immer es ist
- **Letztes Fahrzeug sprengen** (Aktion): Sprengt dein letztes Fahrzeug (mit dir, falls du drin sitzt)

### Kraftstoff & Motor

- **Tanken** (Aktion): Füllt alle Tanks des Fahrzeugs
- **Sofort stoppen** (Aktion): Dein Fahrzeug hält sofort an
- **Unendlich Sprit** (an/aus): Dem Fahrzeug geht nie der Sprit aus
- **Motor laufen lassen** (an/aus): Der Motor läuft weiter, wenn du aussteigst
- **Motor** (Auswahl): Startet oder stoppt den Motor; Auswählen wendet an

### Teile

- **Teileart** (Auswahl): Die Plätze für Teile an deinem Fahrzeug; Auswählen liest sie
- **Teil** (Auswahl): Alle Teile, die dort passen, mit ihrem Namen im Spiel; Auswählen baut es ein
- **Teil abnehmen** (Aktion): Das dort eingebaute Teil kommt ab

### Radio

- **Nächster Song** (Aktion): Springt zum nächsten Song im Radio, das du hörst
- **Radio ausschalten** (Aktion): Schaltet dein Radio aus
- **Radio einschalten** (Aktion): Schaltet dein Radio wieder ein

## Waffen

- **Alle Waffen geben** (Aktion): Füllt jeden freien Platz am Körper (2 Langwaffen, 2 Handwaffen, eine Nahkampfwaffe, eine Wurfwaffe) mit viel Munition
- **Waffe nach Namen** (Auswahl): Alle Waffen des Spiels mit Namen; Auswählen gibt dir eine, wenn du Platz dafür hast
- **Ausrüstungsplatz** (Auswahl): Die fünf Plätze für deine Waffen: Die zwei Optionen darunter gelten für den gewählten
- **Ausrüstung geben** (Aktion): Die Waffen vom oben gewählten Platz, mit ihren Teilen, statt deiner jetzigen
- **Ausrüstung speichern** (Aktion): Behält deine Waffen, mit ihren Teilen, am oben gewählten Platz
- **Diese Ausrüstung benennen** (Aktion): Gibt den Waffen im oben gewählten Platz einen Namen; leer entfernt ihn
- **Aktuelle Waffe fallen lassen** (Aktion): Lässt die Waffe in deinen Händen fallen
- **Alle Waffen entfernen** (Aktion): Nimmt dir alle Waffen weg

### Munition

- **Unendlich Munition** (an/aus): Dein Magazin wird nie leer, du lädst nie nach
- **Kein Nachladen** (an/aus): Dein Magazin wird nie leer, du lädst nie nach
- **Explosive Munition** (an/aus): Kugeln explodieren beim Einschlag
- **Explosionstyp** (Auswahl): Die Explosion der explosiven Munition
- **Brandmunition** (an/aus): Kugeln setzen Getroffenes in Brand
- **Feuertyp** (Auswahl): Das Feuer der Brandmunition
- **Keine Streuung** (an/aus): Die Kugeln treffen, wohin du zielst, und der Kreis wächst beim Feuern nicht
- **Kein Rückstoß** (an/aus): Deine Waffe zieht beim Feuern nicht hoch
- **Volle Munition** (Aktion): So viel Munition jeder Art, wie du tragen kannst
- **Aktuelle Waffe auffüllen** (Aktion): Füllt die Waffe in deinen Händen
- **Alle Munition entfernen** (Aktion): Jede getragene Waffe: leeres Magazin und keine Patronen (Auffüllen gibt sie zurück)

### Schaden

- **One-Hit-Kill** (an/aus): Deine Waffen und Fäuste machen viel mehr Schaden
- **Teleport-Waffe** (an/aus): Schieß irgendwohin, um dorthin zu reisen
- **Schadensmultiplikator** (Auswahl): Wie viel mehr Schaden du machst (One-Hit-Kill geht darüber hinaus)

### Zielen

- **Zielhilfe** (an/aus): Dein Schuss trifft auch die Person, die dem Fadenkreuz am nächsten ist, in einem Kreis (nur Leute des Story-Spiels)
- **Zielhilfe: wohin** (Auswahl): Wo der unterstützte Schuss trifft
- **Zielhilfe: Kreis** (Auswahl): Wie weit jemand vom Fadenkreuz entfernt sein darf, in Grad
- **Kugelstreuung** (Auswahl): Wie weit deine Kugeln streuen, verglichen mit der Waffe selbst (Keine Streuung geht vor, wenn an)
- **Fadenkreuz-Öffnung** (Auswahl): Wie weit sich das Fadenkreuz beim Schießen höchstens öffnet, verglichen mit der Waffe selbst
- **Öffnung pro Schuss** (Auswahl): Wie stark jeder Schuss das Fadenkreuz öffnet, verglichen mit der Waffe selbst
- **Fadenkreuz-Erholung** (Auswahl): Wie schnell sich das Fadenkreuz wieder schließt, verglichen mit der Waffe selbst

## Welt

- **Uhrzeit** (Auswahl): Links und rechts ändern sofort die Uhrzeit
- **Wetter** (Auswahl): Links und rechts ändern sofort das Wetter
- **Zeit einfrieren** (an/aus): Hält die Uhr zur aktuellen Stunde an
- **Tier spawnen** (Auswahl): Wähl ein Tier, dann Auswählen, um es in der Nähe zu spawnen

### Wetter & Himmel

- **Stromausfall** (an/aus): Schaltet die Lichter in der Ferne aus
- **Stimmung** (Auswahl): Wetter und Tageszeit für eine Stimmung. Auswählen wendet an
- **Regen** (Auswahl): Wie stark es regnet; Auswählen wendet an
- **Schnee** (Auswahl): Weiße Flocken (der Hagel des Spiels) bei Regenhimmel und die Schneehöhe am Boden; Aus gibt das Wetter zurück. Auswählen wendet es an
- **Wind** (Auswahl): Wie stark der Wind weht; Auswählen wendet an
- **Blitz** (Aktion): Ein Blitz, jetzt
- **Wellen** (Auswahl): Wie rau die See ist; Auswählen wendet an

### Zeit & Physik

- **Spieltempo** (Auswahl): Zeitlupe für das ganze Spiel
- **Langsam bei offenem Menü** (an/aus): Das Spiel läuft zehnmal langsamer, während du das Menü benutzt
- **Schwerkraft** (Auswahl): Weniger Schwerkraft für dich und alles um dich herum
- **Tageszeit** (Auswahl): Stellt die Uhr; Auswählen wendet an
- **Uhrgeschwindigkeit** (Auswahl): Wie schnell die Uhr des Spiels läuft
- **Meeresspiegel** (Auswahl): Flutet die Stadt oder legt das Meer trocken; Auswählen wendet es an

### Verkehr & Bevölkerung

- **Kein Verkehr** (an/aus): Hält Autos von den Straßen um dich fern
- **Keine Fußgänger** (an/aus): Hält Leute von den Straßen um dich fern
- **Geisterstadt** (an/aus): Kein Verkehr, keine Leute, und die Gegend wird alle paar Sekunden geräumt
- **Verkehrsdichte** (Auswahl): Wie viele Autos herumfahren
- **Fußgängerdichte** (Auswahl): Wie viele Leute herumlaufen
- **Keine Züge** (an/aus): Es fahren keine Züge
- **Keine Boote** (an/aus): Es fahren keine Boote
- **Krawallmodus** (an/aus): Leute auf der Straße bekämpfen sich, manche bewaffnet
- **Aufruhr auch gegen dich** (an/aus): Bei eingeschaltetem Aufruhr sind auch alle gegen dich
- **Gebiet frei halten** (an/aus): Leute und Autos um dich herum werden alle paar Sekunden entfernt (nicht du und deine)
- **Gegend räumen** (Aktion): Entfernt einmal Leute und Autos in der Nähe (nicht dich und die Deinen, nicht die einer Mission)
- **Feuer löschen** (Aktion): Jedes Feuer im Umkreis von 150 m geht aus

### Polizei

- **Kopfgeld und Druck löschen** (Aktion): Deine Sterne, dein Kopfgeld und das Interesse der Polizei verschwinden

#### Fahndung

- **Max. Fahndungsstufe** (Auswahl): Die meisten Sterne, die du bekommen kannst; Auswählen wendet an
- **Fahndung einfrieren** (an/aus): Deine Sterne bleiben, wie sie sind
- **Fahndung löschen** (Aktion): Deine Sterne verschwinden, einmal
- **Fahndung löschen** (Aktion): Die roten Sterne, die die Polizei nach den Fahndungssternen behält: sofort „Fahndung beendet“
- **Erkennung löschen** (Aktion): Die Symbole unter der Fahndung: die Polizei vergisst, was sie dich tragen und fahren sah
- **Sechs-Sterne-Fahndung** (Aktion): Sechs Sterne, mehr als die üblichen fünf
- **Nie verhaftet** (an/aus): Eine Festnahme wird sofort rückgängig gemacht
- **Fahndungsschwierigkeit** (Auswahl): Wie hart die Polizei dich jagt; Auswählen wendet an

#### Verhalten

- **Polizei ignoriert dich** (an/aus): Die Polizei reagiert nicht auf dein Tun
- **Keine Zeugen** (an/aus): Leute um dich herum melden deine Verbrechen nicht
- **Keine Zufallspolizei** (an/aus): Keine Polizeistreifen um dich herum
- **Keine Polizei geschickt** (an/aus): Wenn du gesucht wirst, wird keine Polizei nach dir geschickt
- **Haltung der Polizei** (Auswahl): Wie die Polizei zu dir steht; Auswählen wendet an
- **Haltung der Gangs** (Auswahl): Wie Kriminelle zu dir stehen; Auswählen wendet an
- **Haltung des Militärs** (Auswahl): Wie das Militär zu dir steht; Auswählen wendet an

### NPCs

- **Person spawnen** (Auswahl): Jemand vor dir, wie du oder wie die nächste Person; Auswählen erstellt ihn
- **Reichweite** (Auswahl): Wie weit die Optionen darunter reichen
- **Person nach Namen erschaffen** (Aktion): Gib den Modellnamen einer Person oder ihren Schlüssel 0x... ein: Sie erscheint vor dir

#### Personen

- **Alle ignorieren dich** (an/aus): Niemand reagiert auf dich: Polizei, Gangs oder Passanten
- **Alle fliehen** (an/aus): Passanten laufen vor dir weg
- **Leute in der Nähe einfrieren** (an/aus): Leute um dich herum können sich nicht bewegen
- **Leute in der Nähe unverwundbar** (an/aus): Leute um dich herum können nicht verletzt werden
- **Leute in der Nähe können nicht zielen** (an/aus): Leute um dich herum verfehlen jeden Schuss
- **Leute in der Nähe töten** (Aktion): Alle um dich herum sterben (nicht die andere Figur; eine Mission kann scheitern)
- **Leute in der Nähe hochschleudern** (Aktion): Wirft alle um dich herum in die Luft
- **Leute in der Nähe entwaffnen** (Aktion): Leert die Waffen aller um dich herum
- **Haltung aller** (Auswahl): Wie jede Gruppe zu dir steht; Auswählen wendet an (Neutral ist dem Spiel am nächsten)

#### Fahrzeuge in der Nähe

- **Fahrzeuge in der Nähe einfrieren** (an/aus): Fahrzeuge um dich herum bleiben stehen
- **Fahrzeuge in der Nähe sprengen** (Aktion): Sprengt alle Fahrzeuge um dich herum, außer deinem
- **Fahrzeuge in der Nähe hochschleudern** (Aktion): Wirft alle Fahrzeuge um dich herum in die Luft
- **Türen der Fahrzeuge in der Nähe** (Auswahl): Sperrt oder entsperrt alle Fahrzeuge um dich herum; Auswählen wendet an

#### Bodyguards

- **Leibwächter** (Auswahl): Ein bewaffneter Leibwächter vor dir: unverwundbar, folgt dir und kämpft für dich; Auswählen ruft einen (bis zu sechs)
- **Waffe der Leibwächter** (Auswahl): Was die nächsten Leibwächter tragen
- **Leibwächter entlassen** (Aktion): Deine Leibwächter gehen
- **Leibwächter herholen** (Aktion): Deine Leibwächter, jetzt neben dir
- **Leibwächter-Trupp** (Aktion): Drei weitere Leibwächter auf einmal, mit gewählter Art und Waffe (höchstens sechs)
- **Anvisierte Person anwerben** (Aktion): Die Person, auf die du zielst, wird einer deiner Leibwächter
- **Leibwächter greifen Ziel an** (Aktion): Deine Leibwächter bekämpfen die anvisierte Person, bis sie fällt
- **Leibwächter halten Position** (an/aus): Deine Leibwächter bleiben stehen und kämpfen nur; aus: sie folgen dir wieder

#### Kraftfeld

- **Kraftfeld** (an/aus): Stößt Leute und Fahrzeuge von dir weg
- **Kraftfeldstärke** (Auswahl): Wie stark das Kraftfeld stößt
- **Kraftfeldradius** (Auswahl): Wie weit das Kraftfeld reicht

### Sandbox

- **Telekinese** (an/aus): Ziele auf eine Person oder ein Fahrzeug, um es anzuheben und zu tragen; ein Schuss wirft es
- **Einfrierpistole** (an/aus): Wen oder was du triffst, bleibt an Ort und Stelle, bis du das ausschaltest
- **Schwerkraftpistole** (an/aus): Wen oder was du triffst, schwebt davon, bis du das ausschaltest
- **Betäubungspistole** (an/aus): Wen du beim Schießen anvisierst, der wird bewusstlos
- **Fahrzeugkanone** (an/aus): Jeder Schuss wirft ein Fahrzeug aus dem Verkehr dorthin, wohin du zielst
- **Superschlag** (an/aus): Wen du aus der Nähe triffst, der fliegt davon
- **Feuerberührung** (an/aus): Wen du berührst, der fängt Feuer
- **Feuerspur** (an/aus): Du hinterlässt eine Spur aus Feuer
- **Kettenexplosionen** (an/aus): Ein explodierendes Fahrzeug sprengt die daneben
- **Meteoritenschauer** (an/aus): Meteoriten schlagen um dich herum ein
- **Tornado** (an/aus): Ein Tornado zieht in deiner Nähe umher und reißt Leute und Fahrzeuge mit
- **Schwarzes Loch** (an/aus): Ein schwarzes Loch vor dir zieht Leute und Fahrzeuge an
- **Erdbeben** (an/aus): Der Boden bebt, Leute und Fahrzeuge springen hoch
- **Antigravitation** (an/aus): Leute und Fahrzeuge um dich schweben hoch und kommen herunter, wenn du das ausschaltest
- **Zombies** (an/aus): Passanten gehen mit bloßen Händen auf dich los
- **Autoregen** (an/aus): Fahrzeuge aus dem Verkehr fallen um dich herum vom Himmel
- **Schockwelle** (Aktion): Schleudert alles und jeden um dich herum weg
- **Bodenschlag** (Aktion): Du springst und kommst hart auf: Die Landung ist eine Schockwelle
- **Schleudersitz** (Aktion): Schleudert dich aus dem Fahrzeug in die Luft

### Eine Person

- **Anvisierte Person wählen** (Aktion): Die Option darunter wirkt auf die Person, auf die du zielst
- **Was tun** (Auswahl): Gilt für die gewählte Person oder die, auf die du zielst; Auswählen führt es aus

### Objekte

- **Anvisiertes Objekt wählen** (Aktion): Die Option darunter wirkt auf das Objekt (oder Fahrzeug), auf das du zielst
- **Was damit tun** (Auswahl): Gilt für das gewählte Objekt; Auswählen führt es aus
- **Objekt erzeugen** (Auswahl): Alltägliche Objekte des Spiels; Auswählen stellt eines vor dich und wählt es
- **Objekte in deiner Nähe** (Auswahl): Alle im Umkreis von 30 m, die nächsten zuerst; Auswählen wählt eines
- **Objekte neu auflisten** (Aktion): Liest die Objekte um dich herum neu, für die Liste oben
- **Objekt nach Namen erschaffen** (Aktion): Gib den Modellnamen eines Objekts oder seinen Schlüssel 0x... ein: Es steht dann vor dir und ist gewählt
- **Schritt** (Auswahl): Wie weit Hoch, Runter, Weg, Näher, Links und Rechts das Objekt jedes Mal bewegen
- **Drehschritt** (Auswahl): Wie weit Nach links und Nach rechts drehen es jedes Mal drehen

### Szenen

- **Szenenplatz** (Auswahl): Die zehn Plätze für Szenen: Die Optionen darunter gelten für den gewählten
- **Szene speichern** (Aktion): Merkt sich jedes mit ViceX aufgestellte Objekt dort, wo es jetzt steht
- **Szene wieder aufbauen** (Aktion): Erschafft ihre Objekte neu, jedes an seinem Platz: Sei in der Nähe oder benutze zuerst Zur Szene gehen
- **Zur Szene gehen** (Aktion): Bringt dich dorthin, wo du beim Speichern standest
- **Diese Szene benennen** (Aktion): Gib einen Namen für den gewählten Platz ein
- **Deine aufgestellten Objekte löschen** (Aktion): Jedes Objekt, das ViceX seit dem Spielstart erschaffen hat, verschwindet; gespeicherte Szenen bleiben

### Challenges

- **Chaosmodus** (an/aus): Ab und zu eine Überraschung, mit Countdown auf dem Bildschirm. Wird nicht gespeichert
- **Wie oft** (Auswahl): Die Zeit zwischen zwei Überraschungen
- **Wie wild** (Auswahl): Welche Überraschungen kommen können: alle oder nur solche, die dich nicht verletzen
- **Jetzt eine Überraschung** (Aktion): Sofort eine der Überraschungen des Chaosmodus, ob er an ist oder nicht
- **Überlebe die Polizei** (Aktion): Fünf Sterne und eine Uhr, bis du sie loswirst oder stirbst. Nochmal wählen zum Stoppen
- **Deine Rekorde** (Aktion): Deine besten Zeiten und Sprünge, zehn Sekunden auf dem Bildschirm
- **Rekorde löschen** (Aktion): Löscht alle Rekorde; zweimal innerhalb von 3 s wählen

## Teleport

- **Zum Wegpunkt** (Aktion): Reise zum Wegpunkt auf der Karte
- **Orte** (Auswahl): Wähl einen Ort, dann Auswählen, um dorthin zu reisen
- **Vorwärts** (Aktion): Spring ein paar Meter nach vorn
- **Letztes Fahrzeug** (Aktion): Setzt dich zurück in dein zuletzt genutztes Fahrzeug

### Plätze

- **Plätze von** (Auswahl): Welche Plätze die Liste darunter zeigt; Auswählen listet sie neu auf
- **Platz** (Auswahl): Auswählen bringt dich dorthin

### Gespeicherte & eigene

- **Ort speichern** (Auswahl): Wähl einen Platz, dann Auswählen, um deinen Standort zu speichern
- **Zum Ort gehen** (Auswahl): Wähl einen Platz, dann Auswählen, um dorthin zu reisen
- **Ort benennen** (Auswahl): Wähl einen Platz, dann Auswählen, um ihn zu benennen; leer entfernt den Namen
- **Zu Koordinaten** (Aktion): Tippe x y z (wie Koordinaten sie zeigt) und reise hin
- **Zur anderen Figur** (Aktion): Bringt dich zur anderen Figur der Story
- **Letzten Teleport rückgängig machen** (Aktion): Zurück dorthin, wo du vor deinem letzten Teleport warst
- **Ins nächste Fahrzeug** (Aktion): Setzt dich ans Steuer des nächsten Fahrzeugs

## Partner

- **Partner rufen** (Auswahl): Wähl ein Aussehen, dann Auswählen. Er folgt dir und kämpft mit
- **Partner unverwundbar** (an/aus): Dein Partner kann nicht verletzt werden
- **Partner entlassen** (Aktion): Schickt deinen Partner weg
- **Andere Figur holen** (Aktion): Die andere Figur der Story, neben dir
- **Andere Figur unverwundbar** (an/aus): Die andere Figur kann nicht verletzt werden
- **Beziehung** (Auswahl): Die Beziehung von Jason und Lucia; Auswählen setzt sie (sichere zuerst deinen Spielstand)
- **Beziehung halten** (an/aus): Die Beziehung bleibt auf der oben gewählten Stufe, egal was die Geschichte tut

## Missionen

- **Abschnitt überspringen** (Aktion): Überspringt den Abschnitt deiner Mission, wie das Spiel selbst es tut
- **Mission überspringen** (Aktion): Überspringt alle restlichen Abschnitte, alle paar Sekunden einen, bis die Mission vorbei ist
- **Abschnitt neu starten** (Aktion): Startet deinen Abschnitt ab seinem Kontrollpunkt neu
- **Mission neu starten** (Aktion): Startet deine Mission neu
- **Mission abbrechen** (Aktion): Bricht deine Mission ab
- **Mission scheitern lassen** (Aktion): Lässt die aktuelle Mission wie im Spiel scheitern: du stirbst. Zweimal drücken

## Werkzeuge

- **Spielinfo** (Aktion): ViceX-Version und was es im Spiel gefunden hat
- **Einstellungen exportieren** (Aktion): Kopiert deine Einstellungen nach vicex\settings-export.ini
- **Deinen Zustand loggen** (Aktion): Schreibt die Referenzen deiner Figur und Fahrzeuge in vicex.log
- **Spielstatistiken speichern** (Aktion): Schreibt alle Statistiken des Spiels in eine Datei im Ordner vicex
- **Befehlskonsole** (Aktion): Führt einen Befehl aus actions.txt aus; Ergebnisse in vicex.log
- **FPS-Kosten** (Aktion): Was ViceX gerade an Bildern pro Sekunde kostet und welche Optionen am meisten
- **Letzter Absturz** (Aktion): Was über den letzten Absturz des Spiels bekannt ist
- **Absturzbericht kopieren** (Aktion): Legt den Bericht zum letzten Absturz in die Zwischenablage, zum Einfügen, wo du um Hilfe bittest

### Spielstand-Kopien

- **Automatische Kopien** (Auswahl): Deine Spielstände werden beim Spielstart und vor einer Option kopiert, die sie ändert
- **Spielstände jetzt kopieren** (Aktion): Eine Kopie deiner jetzigen Spielstände, die ViceX nie löscht
- **Bisherige Kopien** (Aktion): Wie viele Kopien es gibt und wann die letzte gemacht wurde
- **So geht es zurück** (Aktion): Eine Kopie spielst du bei geschlossenem Spiel zurück

### Regeln

- **Meine Regeln benutzen** (an/aus): Aus: Keine Regel tut etwas, und alle bleiben, wie du sie gemacht hast
- **Regel** (Auswahl): Die acht Plätze für Regeln: Die Zeilen darunter sind die gewählte
- **Wenn** (Auswahl): Was passieren muss, damit die Regel etwas tut
- **Tu das** (Auswahl): Einer deiner Favoriten: Drück F auf einer Option, um sie hier zu haben
- **Setze es auf** (Auswahl): Worauf die Option gesetzt wird, wenn die Regel anfängt
- **Wenn es endet** (Auswahl): Ob die Option wieder wie vorher wird, sobald es vorbei ist
- **Diese Regel leeren** (Aktion): Leert den oben gewählten Platz
- **Meine Regeln als Text kopieren** (Aktion): Alle deine Regeln als Add-on, zum Einfügen, wo du es teilst

### Add-ons

- **Ordner neu lesen** (Aktion): Sucht noch einmal nach Add-ons in mods\vicex\addons
- **Aus dem machen, was gerade an ist** (Aktion): Merkt sich jede eingeschaltete Option mit ihrem Wert unter deinem Namen
- **Aus der Zwischenablage hinzufügen** (Aktion): Kopiere zuerst den Text eines Add-ons: Es kommt zu den anderen, und du benutzt es, wann du willst
- **Eines als Text kopieren** (Auswahl): Auswählen legt es in die Zwischenablage, zum Einfügen, wo du es teilst
- **Das letzte rückgängig machen** (Aktion): Setzt die Optionen zurück, die das letzte Add-on geändert hat
- **Recording** (Aktion): Black bars, no HUD and nobody after you, for videos (ViceX)
- **Safety net** (Aktion): Two rules: heals you when your health is low, and puts your vehicle back on its wheels (ViceX)
- **Storm night** (Aktion): Midnight with thunder, empty streets and the clock stopped (ViceX)
- **Sunset drive** (Aktion): Evening light, little traffic, no police and a car that takes no damage (ViceX)

### Bilder

- **Bilder machen** (Auswahl): Neben dem Menü zur aktuellen Option zu sehen. ViceX blendet sich beim Aufnehmen kurz aus
- **Bild des letzten Fahrzeugs** (Aktion): Vom zuletzt erschaffenen, so wie es jetzt zu sehen ist: Dreh zuerst die Kamera
- **Wo sie liegen** (Aktion): Bilder bleiben auf deinem PC, ViceX schickt sie nirgendwohin

## Anzeige

- **Tacho** (an/aus): Zeigt beim Fahren deine Geschwindigkeit
- **Geschwindigkeitseinheit** (Auswahl): km/h oder mph für den Tacho
- **Koordinaten** (an/aus): Zeigt deine Position in der Welt
- **FPS-Anzeige** (an/aus): Zeigt Bilder pro Sekunde
- **Spiel-HUD ausblenden** (an/aus): Blendet Radar und Spiel-HUD aus
- **Hilfezeile** (an/aus): Zeigt diese Zeile unter dem Menü
- **Hinweise** (an/aus): Eine Zeile unten, wenn eine Taste helfen kann: Fahrzeug auf dem Dach, wenig Gesundheit, Polizei hinter dir
- **Wegpunkt-Markierung** (an/aus): Der Wegpunkt der Karte auf dem Bildschirm, mit Entfernung
- **Alle Anzeigen aus** (Aktion): Schaltet alles aus, was ViceX über das Spiel zeichnet: ESP, Fadenkreuz, Monitore, Tacho, Koordinaten, FPS, Wegpunkt-Markierung

### Kamera und HUD

- **Nachtsicht** (an/aus): Die Nachtsicht des Spiels
- **Wärmebild** (an/aus): Die Wärmebildsicht des Spiels
- **Karte aufdecken** (an/aus): Entfernt den Nebel von Karte und Minikarte, solange aktiv; Entdecktes bleibt, wie es war
- **Minikarten-Zoom** (Auswahl): Wie viel der Stadt die Minikarte zeigt
- **Sauberer Bildschirm** (an/aus): Zum Aufnehmen: bei geschlossenem Menü zeigt ViceX nichts, auch keine Hinweise (nur die Kinobalken bleiben). Nicht gespeichert

#### Kamera

- **Ego-Perspektive** (an/aus): Die eigene Ego-Perspektive des Spiels, zu Fuß
- **Ego-Perspektive in Fahrzeugen** (an/aus): Mit Ego-Perspektive an: auch in Fahrzeugen
- **Kinobalken** (an/aus): Schwarze Balken oben und unten am Bildschirm
- **Kein Kamerawackeln** (an/aus): Die Kamera wackelt nicht
- **Betrunken-Effekt** (an/aus): Du gehst und siehst wie betrunken
- **Stärke der Bildfilter** (Auswahl): Wie stark die Bildfilter des Spiels sind
- **Bildeffekte entfernen** (Aktion): Beendet die laufenden Bildeffekte

#### Kameraplätze

- **Freie Kamera** (an/aus): Die Kamera löst sich von deiner Figur: Steuere sie wie im Flugmodus. Deine Figur wartet, wo sie ist
- **Tempo der freien Kamera** (Auswahl): Wie schnell sich die freie Kamera bewegt (schneller mit gehaltenem Sprint)
- **Zur Kamera gehen** (Aktion): Bei freier Kamera: deine Figur wird dort auf den Boden gesetzt
- **Kameraplatz** (Auswahl): Die fünf Plätze für die freie Kamera: die zwei Optionen darunter nutzen den gewählten
- **Kamera zum gespeicherten Platz** (Aktion): Bei freier Kamera: sie geht an den oben gewählten Platz
- **Kameraplatz speichern** (Aktion): Bei freier Kamera: merkt sich ihre Stelle am oben gewählten Platz

#### Fadenkreuz & Monitore

- **Fadenkreuz** (Auswahl): Ein ViceX-Fadenkreuz in der Bildschirmmitte
- **Fadenkreuzfarbe** (Auswahl): Die Farbe des Fadenkreuzes
- **Fadenkreuzgröße** (Auswahl): Die Größe des Fadenkreuzes
- **Spielermonitor** (an/aus): Gesundheit, Werte, Sterne, Position und Tempo auf dem Bildschirm
- **Leistungsmonitor** (an/aus): Bilder pro Sekunde und Speicher des Spiels auf dem Bildschirm

### ESP

- **Nur Feinde** (an/aus): Personen: nur die, die gegen dich kämpfen
- **Tote ausblenden** (an/aus): Kein Rahmen um Tote
- **Höchstens angezeigt** (Auswahl): Wie viele das ESP höchstens zeichnet, die nächsten zuerst (weniger kostet weniger)
- **Personen** (an/aus): Ein Rahmen um jede Person in der Nähe: weiß, blau für Polizei, rot bei Kampf gegen dich, grün für die andere Figur
- **Fahrzeuge** (an/aus): Ein gelber Rahmen um jedes Fahrzeug in der Nähe
- **Gesundheitsbalken** (an/aus): Die Gesundheit neben jedem Rahmen
- **Namen und Entfernung** (an/aus): Was es ist und wie weit
- **Linien** (an/aus): Eine Linie vom unteren Bildschirmrand zu jedem
- **Reichweite** (Auswahl): Wie weit das ESP schaut
- **Rahmenstil** (Auswahl): Wie die Rahmen aussehen
- **Pfeile zu Feinden** (an/aus): Ein Pfeil um das Fadenkreuz zu jeder Person, die dich außerhalb des Bildschirms bekämpft

## Einstellungen

- **Sprache** (Auswahl): Die Sprache des Menüs
- **Menütaste** (Auswahl): Taste, die ViceX öffnet
- **Mit Gamepad öffnen** (Auswahl): Gamepad-Tasten, die ViceX öffnen. Bei PlayStation: R1 + rechts, L1 + R1 oder L3 + R3 (beide Sticks gedrückt). Aus überlässt das Gamepad dem Spiel
- **Menüstil** (Auswahl): Seitenleiste zeigt die Bereiche neben ihren Optionen. Aurora und Obsidian sind eine Liste, Hologramm ist Glas
- **Menügröße** (Auswahl): Wie groß das Menü ist. Mittel passt für die meisten Bildschirme
- **Menüposition** (Auswahl): Linker oder rechter Bildschirmrand
- **Akzentfarben** (Auswahl): Reaktiv folgt dem Bereich, in dem du bist. Fest nutzt eine Farbe
- **Feste Farbe** (Auswahl): Die Farbe, wenn die Akzentfarben fest sind
- **Verfolgungsfarben bei Fahndung** (an/aus): Das Menü blinkt rot und blau, während die Polizei dich jagt
- **Animiertes Logo** (an/aus): Ein Licht fährt bei jedem Öffnen des Menüs einmal das X im Menükopf nach
- **Bewegung reduzieren** (an/aus): Im Menü bewegt sich nichts von selbst: kein Gleiten, kein Lichtstreifen, kein Flackern, keine blinkenden Polizeifarben
- **Menütöne** (an/aus): Die kleinen Töne beim Bewegen, Auswählen und Zurückgehen im Menü. Der Ton des Spiels bleibt, wie er ist
- **Willkommensbild** (Auswahl): Die Begrüßung beim Spielstart: einmal je neuer Version, jedes Mal oder nie
- **Favoriten-Tastenkürzel** (Auswahl): Führt deine ersten neun Favoriten ohne Menü aus, in der Reihenfolge der Liste
- **Tastenkürzel** (Auswahl): Die Tasten deiner Optionen: K auf einer Option gibt ihr eine. Auswählen entfernt die gezeigte
- **Zurücksetzen** (Aktion): Schaltet alle Optionen aus. Orte, Profile und Favoriten bleiben
- **Unser Discord** (Aktion): Kopiert den Einladungslink: Hilfe, Neuigkeiten und neue Versionen
- **Stern auf GitHub** (Aktion): Kopiert den Link. Ein Stern hilft anderen, ViceX zu finden
- **Über ViceX** (Aktion): Zeigt die laufende Version und die Credits

### Tasten

- **Taste fürs Schnellrad** (Auswahl): Halten zeigt deine ersten acht Favoriten im Kreis; Pfeile oder 1 bis 8 wählen, Loslassen benutzt es
- **Schnellrad am Gamepad** (Auswahl): Halte beide Tasten und zeig mit einem Stick; Loslassen benutzt das Gewählte
- **Taste für Hinweise** (Auswahl): Tut, was der Hinweis sagt: richtet dein Fahrzeug auf, heilt dich oder wird die Polizei los

### Profile

- **Speichern in** (Auswahl): Wähl einen Platz, dann Auswählen, um alle Optionen dort zu speichern
- **Laden** (Auswahl): Wähl einen Platz, dann Auswählen, um zu seinen Optionen zu wechseln
- **Klar** (Auswahl): Wähl einen Platz, dann Auswählen, um ihn zu leeren
- **Umbenennen** (Auswahl): Wähle einen Platz, dann Auswählen, um ihm einen Namen zu geben
- **Exportieren** (Auswahl): Wähle einen Platz, dann Auswählen, um ihn nach vicex\profiles\profile-1.ini (2, 3) zu schreiben und zu teilen
- **Importieren** (Auswahl): Wähle einen Platz, dann Auswählen, um vicex\profiles\profile-1.ini (2, 3) hineinzulesen

### Hologramm

- **Glas** (Auswahl): Wie durchsichtig das Menü ist. Klareres Glas ist auf hellen Szenen schwerer lesbar
- **Tönung** (Auswahl): Farbe der Ränder, Linien und des Kopfes
- **Leuchten** (Auswahl): Stärke des Auswahlleuchtens
- **Scanlines** (an/aus): Feine waagerechte Linien über dem Menü
- **Lichtschweif** (an/aus): Ein Lichtband, das über das Menü zieht
- **Farbversatz** (an/aus): Ein leichter Farbversatz bei hervorgehobenem Text
- **Einblend-Flackern** (an/aus): Das Menü flackert beim Öffnen auf
- **Eckmarken** (an/aus): Klammern an den Ecken des Menüs
- **Hologramm-Standard wiederherstellen** (Aktion): Zurück zum Standardaussehen

