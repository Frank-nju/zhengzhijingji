#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
dir=${1:-delivery}
mkdir -p "$dir" cache
g++ src/proof.cpp -std=c++17 -O2 -ffast-math -march=native -fopenmp -Wno-narrowing -o cache/proof
cache/proof | ffmpeg -hide_banner -nostdin -loglevel error -y -f rawvideo -pixel_format rgb24 -video_size 1596x932 -framerate 20 -i pipe:0 -filter_complex_threads 2 -filter_complex "scale=798:466:flags=lanczos,split[x][p];[p]palettegen=max_colors=236:stats_mode=full[lut];[x][lut]paletteuse=dither=bayer:bayer_scale=4:diff_mode=rectangle" -final_delay 73 -loop 0 "$dir/羊城入画_八组楼成字.gif"
