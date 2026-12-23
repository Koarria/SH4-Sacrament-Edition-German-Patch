# GitHub Actions – Windows-Installer bauen

## 0.268.0 (Sacrament Edition 1.0.5)

Secret `SH4_RECIPE_0268_XZ_B64` mit privater Rezeptur hinterlegen. Workflow `build-v0268.yml` manuell starten. Optional `publish` aktivieren. SHA-256 wird gegen die getestete EXE geprüft.


## 0.267.0 (Sacrament Edition 1.0.4)

Der versionierte Workflow [Build 0.267.0 beta](/Koarria/SH4-Sacrament-Edition-German-Patch/actions/workflows/build-v0267.yml) benötigt das Repository-Secret `SH4_RECIPE_0267_XZ_B64`. Den vollständigen Inhalt der separat bereitgestellten privaten Datei `SH4_RECIPE_XZ_B64_0.267.0.txt` hinterlegen (Settings → Secrets and variables → Actions → New repository secret). Die Rezeptur gehört nicht in Git, öffentliche Issues oder Logs. Die früheren Secrets und Workflows bleiben unberührt.

Actions → Build 0.267.0 beta (Sacrament 1.0.4) → Run workflow → main. Standardmäßig wird nur gebaut, getestet und das Artefakt bereitgestellt. Mit der Option Publish verified beta after build wird anschließend der Pre-release erstellt, wenn alle Prüfungen erfolgreich waren.

Die EXE muss byteidentisch mit dem unter Windows getesteten Kandidaten sein. SHA-256: `bc02c8088d6ee9f6ad5f5a79152aea04fda6d6563999958e6f637b961380c091`. Bei Abweichung bricht der Workflow vor dem Upload ab. Der private Spielbestand wird nicht auf GitHub übertragen.

## Historische Build-Anleitung (0.265.0)

Der Build ist für das **private** Repository und ausschließlich für manuell gestartete Runs auf main konfiguriert. Kein automatischer öffentlicher Release. Die Original-Spieldateien und die Patch-Rezeptur werden nicht in Git eingecheckt.

## Einmalige Einrichtung

Unter Settings → Secrets and variables → Actions → New repository secret den Namen `SH4_RECIPE_XZ_B64` und den vollständigen Inhalt der separat bereitgestellten privaten Datei `SH4_RECIPE_XZ_B64_0.265.0.txt` hinterlegen. Die Datei enthält ausschließlich die komprimierte, optimierte Patch-Rezeptur, keine Zugangsdaten. Nicht als Git-Datei hochladen oder in Issues kopieren. Der Wert wird im Workflow nicht ausgegeben. Die Rezeptur wird anhand ihres bekannten SHA-256 validiert.

## Build starten

Actions → Build Windows beta (private) → Run workflow → main. Die Option Create an unpublished GitHub beta release draft after a verified build ist standardmäßig deaktiviert. Aktivieren nur, wenn zusätzlich ein unveröffentlichter Release-Entwurf erstellt werden soll. Kein bestehender Release wird automatisch verändert.

Auf Debian 13 wird die x64-Windows-EXE gebaut. Der Workflow testet die Patch-Befehlsvalidierung und verifiziert den bekannten SHA-256 der EXE. Wenn GitHubs Compiler/Toolchain eine abweichende EXE erzeugt, schlägt der Build absichtlich fehl und lädt nichts hoch. Ein erfolgreicher Build stellt EXE und Prüfsumme als Actions-Artefakt für 7 Tage bereit.

Die vollständigen 44-Dateien-Regressionsprüfungen benötigen private Spielfixtures; diese gehören nicht ins Git-Repository. Sie wurden offline durchgeführt. Ein GitHub-Build ist kein Ersatz für den Windows-/Ingame-Test.

Vor öffentlicher Freigabe Rechte klären, das Secret entfernen bzw. Zugang einschränken und alte private Build-Artefakte prüfen. Secrets sind keine Lizenzfreigabe. Repository bis zur Freigabe privat lassen.

Die Version 0.265.0 wird ausschließlich mit der passenden Rezeptur gebaut; für spätere Versionen Rezeptur, Versionswerte und Prüfsummen gemeinsam aktualisieren.
