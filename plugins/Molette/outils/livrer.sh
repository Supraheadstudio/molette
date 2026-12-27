#!/bin/bash
# livrer.sh DOSSIER_ALBUM SORTIE : fabrique les éditions française et anglaise
set -e; cd "$(dirname "$0")/.."; A="$1"; O="$2"; N="White Ritual - VST - Molette"
g++ -std=c++17 -O2 -w -Isrc outils/precuire.cpp src/libs.cpp -o /tmp/precuire
for L in fr en; do D="$O/$L/$N"; rm -rf "$O/$L"; mkdir -p "$O/$L"; cp -r "build/$N" "$D"; S=skins; [ $L = en ] && S=skins_en
  rm -rf "$D/Plugin Skins"; cp -r $S "$D/Plugin Skins"; cp -r browser_images "$D/Plugin Skins/"; mkdir -p "$D/Content/Album"; cp -r "$A"/* "$D/Content/Album/"; printf $L > "$D/Content/langue.txt"; cp LICENSE LICENSE-AUDIO.txt LICENCES-TIERS.txt "$D/"
  mkdir -p /tmp/vide_$$; MOLETTE_RACINE=/tmp/vide_$$ /tmp/precuire "$D"; rm -rf /tmp/vide_$$; done
