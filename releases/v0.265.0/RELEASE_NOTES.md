## Erster Beta-Release – Deutscher Sprachpatch

Inoffizielle deutsche Textlokalisierung für **Silent Hill 4: The Room – Sacrament Edition**. Das Originalspiel (PC/GOG) und die passende, separat installierte Mod werden vorausgesetzt.

### Umfang

- Deutsche Menüs und Mod-Einstellungen, Untertitel, Gegenstandsbeschreibungen, Dokumente, Fundmeldungen und Interaktionen.
- Gezielte Korrekturen an 72 bereits vorhandenen deutschen Originaltexteinträgen (75 Änderungen).
- Grafischer Windows-x64-Installer mit Ordnerauswahl, Kompatibilitätsprüfung, automatischer Sicherung und Wiederherstellung.
- Lokale Originaldateien werden zur Rekonstruktion benutzt; keine vollständigen Mod-Textdateien im Installer. Version 0.265.0 erzeugt dieselben 44 Zieldateien wie 0.264.0.
- Kein Python und kein Inno Setup zur Laufzeit erforderlich.

Originalton und in Texturen eingebettete Beschriftungen werden nicht verändert. Englische Resttexte, unvollständig getestete Spielpfade und Darstellungsprobleme sind möglich.

### Installation

1. Spiel und Launcher schließen.
2. Falls bereits ein älterer Sprachpatch installiert wurde, diesen mit passender Sicherung zurücknehmen. Wer 0.264.0 bereits erfolgreich installiert hat, braucht für 0.265.0 kein Spiel-Update.
3. EXE aus den Release-Assets herunterladen und starten.
4. Über **Ordner auswählen…** den Hauptspielordner (mit `d3d8.dll` und `SH4Lab_Items`) auswählen.
5. **Dateien prüfen**; nur bei 44 passenden Originaldateien installieren.
6. **Deutsch installieren** und im Spiel Deutsch aktivieren.

Der Installer prüft die exakte Dateiversion, nicht nur den Versionsnamen. Andere Mod-Updates und die Classic-Variante werden nicht als kompatibel vorausgesetzt. Bei Prüffehlern nicht erzwingen.

### Wiederherstellung

Sicherung neben dem Spielordner behalten. Der Ordnersuffix bleibt aus Kompatibilitätsgründen `_Deutsch_Backup_0264`. Die Installer 0.264.0 und 0.265.0 können ihre Sicherungen gegenseitig wiederherstellen, sofern Pfad und Hashes passen. Bei Fehlern nicht ohne geklärte Dateiintegrität weiterspielen.

### Download und Prüfsumme

Datei: `SH4_Deutsch_Installer_0.265.0.exe` (125.952 Bytes, Windows x64, unsigniert)

SHA-256:
```
91d85de53722794b0d5dfbc935a184f1f431d643fcc9ef299b2d38457ec0fa03
```

Prüfung mit PowerShell im Downloadordner:
```powershell
Get-FileHash .\SH4_Deutsch_Installer_0.265.0.exe -Algorithm SHA256
```

Bei einer Sicherheitswarnung nicht pauschal Schutzmaßnahmen deaktivieren; Quelle und Prüfsumme prüfen, Erkennung gegebenenfalls melden.

### Teststatus

44/44 Ziel-Dateien offline bytegenau reproduziert; manipulierte Quellen abgewiesen; Installation, Rollback nach simulierten Schreibfehlern und Wiederherstellung einschließlich älterer Sicherungen offline geprüft. Der Installer wurde reproduzierbar gebaut. Der GitHub-Actions-Build war erfolgreich und erzeugte die EXE mit exakt der angegebenen SHA-256-Prüfsumme. Der Projektinhaber bestätigte den Windows-Praxistest (Installation, Spielstart, Laden und Wiederherstellung) am 22.12.2026. Ein vollständiger Ingame-Durchlauf steht noch aus.

### Rückmeldungen

[Fehler melden](https://github.com/Koarria/SH4-Sacrament-Edition-German-Patch/issues) (bitte Patchversion, Situation, Screenshot bzw. Fehlermeldung angeben). Keine vollständigen Spieldateien, Sicherungen oder persönlichen Daten hochladen.

Vielen Dank an das [Sacrament Edition](https://sh4se.com/)-Projekt. Dieser Sprachpatch ist ein eigenständiges, inoffizielles Fanprojekt.
