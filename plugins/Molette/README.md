# Molette pour MPC (White Ritual)

Lecteur de musique à molette, version MPC de l'appli Molette.

- `src/coeur.hpp` : tout le lecteur (navigation, file, lecture, égaliseur), sans dépendance au SDK
- `src/biblio.hpp` : lecture des disques, index, pochettes ; `src/tags.hpp` : étiquettes ; `src/decode.hpp` : décodage en flux
- `src/Molette.cpp` : habillage pour la MPC, deux fils à priorité basse (lecteur, bibliothèque)
- `ecran.py` : dessine `skins/` (images, TUI.json, Q-Links.json)
- `web/` : le simulateur

Compiler : `python3 plugins/Molette/ecran.py && python3 tools/build.py plugins/Molette`

Ce qui marche : MP3, FLAC, WAV, AIFF, Ogg Vorbis. Non lu : M4A/AAC, Opus, fichiers protégés.
Écrit sur le disque : `Molette/` (index, favoris, écoutes, apparence) et les planches de pochettes dans `Plugin Skins/`. Lumière des pads (allumée par défaut pendant la lecture) : `src/pads.hpp`, spectacles dans `src/spectacles.hpp`. Aperçus de pochettes : `outils/motifs.py`, `outils/teintes.py`.
Effets DJ : `src/dj.hpp`. Visuels : `art/visuels/`. Licences des composants : `LICENCES-TIERS.txt`.

Licences : code MIT ; SDK Akai MIT ; dr_libs (David Reid) domaine public / MIT-0 ; stb (Sean Barrett) domaine public / MIT.
