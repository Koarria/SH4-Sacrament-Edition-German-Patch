# Änderungen

## 0.268.0 – Beta für Sacrament Edition 1.0.5

- Bestehende Übersetzung auf Mod-Version 1.0.5 portiert.
- Neun Texte der Schrankfunktion und zwei Endkampf-Hinweise übersetzt.
- 105 Menüeinträge berücksichtigt; 43 weitere Dateirezepturen unverändert.
- Windows-Funktionstest durch Projektinhaber erfolgreich bestätigt. Kein vollständiger Spieldurchlauf.

Saubere Sacrament Edition 1.0.5 erforderlich. Ältere Backups nicht über aktualisierte Mod-Dateien zurückspielen. Eigene Sicherungs-ID 0268. Schrank-Reset betrifft alle Spielstände.

SHA-256: `583dc8260b0d2e9c14ba302e2c059691e811aeab816e7908d83c4281d64ee86d`


## 0.267.0 – Beta-Kandidat für Sacrament Edition 1.0.4

- Bestehende Übersetzung auf das Mod-Update 1.0.4 portiert; neue spielrelevante Textpfade statisch geprüft.
- 44 Dateiziele mit SHA-256-Prüfung; eigener Sicherungssuffix 0267.
- Windows-Praxistest (Installation, Start, Laden, Wiederherstellung) am 23.12.2026 durch Projektinhaber bestätigt. Vollständiger Ingame-Durchlauf steht aus.

## 0.266.0 – Beta-Hotfix

- Sechs englische Resttexte korrigiert, siehe Release-Notizen.

## 0.265.0 – Testkandidat (Installer-Optimierung)

- Alle 44 gepatchten Dateien bleiben byteidentisch zu 0.264.0; keine Änderung der Übersetzung oder Spielmechanik.
- Keine vollständigen Mod-Textdateien im Installer; unveränderte Daten werden aus der lokal geprüften Quelle übernommen.
- EXE 28,28 % kleiner (125.952 statt 175.616 Bytes).
- SHA-256-Prüfung, GUI und Sicherungskompatibilität mit 0.264.0 bleiben erhalten.
- Offline-Regressionsprüfungen einschließlich beschädigter Quellen/Sicherungen, simulierter Schreibfehler und Wiederherstellung bestanden. Windows-Praxistest durch Projektinhaber bestätigt: Installation, Spielstart, Laden und Wiederherstellung. Ein vollständiger Ingame-Durchlauf steht aus.
- GitHub Actions hat den Installer byteidentisch gebaut; erstes Beta-Release mit geprüfter Prüfsumme vorbereitet.

## 0.264.0 – Testkandidat

- Enthält die Mod-Übersetzung aus 0.262.0.
- 75 gezielte Textkorrekturen in 72 bestehenden deutschen Originaltexteinträgen, darunter Bedienhinweise, Gegenstands- und Menütexte.
- Native Windows-Oberfläche mit Ordnerauswahl, Kompatibilitätsprüfung, Installation und Wiederherstellung.
- 44 Dateiziele mit SHA-256-Prüfung; bei inkompatiblen Quellen wird die Installation vor der Änderung abgebrochen.
- Automatische Sicherung der betroffenen Dateien.

Offline wurden alle 44 erwarteten Ausgaben rekonstruiert und manipulierte Quellen abgewiesen. Installations- und Wiederherstellungsvorgänge einschließlich simulierter Schreibfehler wurden offline getestet. Ein vollständiger Windows- und Ingame-Test steht noch aus.
