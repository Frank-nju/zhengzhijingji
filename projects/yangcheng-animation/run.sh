#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p cache
node src/vector.cjs
node src/music.cjs cache/score.wav
bash build.sh
bash check.sh
if [[ "${1:-}" == "check" ]];then
 ./world 1280 3 20 121 161 209 245 286 336 368 412 468 496 537 588 635 675 722 760 800 850 884 928 977 1010 1056 1109 1288
 exit 0
fi
bash render.sh
bash deliver.sh
bash proof.sh
bash stills.sh
