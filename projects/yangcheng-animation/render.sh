#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p cache
width=${WIDTH:-3840}
height=$((width*9/16))
./world "$width" "${WORKERS:-7}" pipe 0 1320 2>cache/main.log | ffmpeg -hide_banner -loglevel error -y -f rawvideo -pixel_format rgb24 -s:v "${width}x${height}" -r 60 -i pipe:0 -an -filter_threads 3 -vf 'scale=in_range=full:out_range=tv:out_color_matrix=bt709:flags=accurate_rnd+lanczos,format=yuv420p' -c:v libx264 -crf 16.5 -preset veryfast -threads 5 -g 60 -bf 3 -colorspace bt709 -color_primaries bt709 -color_trc bt709 -color_range tv -movflags +faststart cache/master4.mp4
