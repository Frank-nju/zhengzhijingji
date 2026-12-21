#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
dir=${1:-delivery}
mkdir -p "$dir"
full="$dir/寻影广州_羊城入画_4K60.mp4"
web="$dir/寻影广州_羊城入画_1080P60.mp4"
flags=(-hide_banner -loglevel error -y)
sound=(-af 'volume=-1.2dB' -c:a aac -b:a 224k -movflags +faststart)
ffmpeg "${flags[@]}" -i cache/master4.mp4 -i cache/score.wav -map 0:v -map 1:a -c:v copy "${sound[@]}" "$full"
ffmpeg "${flags[@]}" -threads 4 -i cache/master4.mp4 -framerate 60 -i art/credits.png -i cache/score.wav -filter_complex_threads 4 -filter_complex "[0:v]scale=1920:1080:flags=lanczos+accurate_rnd,format=yuv420p[base];[1:v]scale=1920:1080:flags=lanczos,format=rgba,loop=loop=109:size=1:start=0,setpts=N/(60*TB)+20/TB,fade=t=in:st=20.23:d=0.54:alpha=1[caption];[base][caption]overlay=x=0:y=0:eof_action=repeat:format=yuv420:enable='gte(t,20)'[o]" -map "[o]" -map 2:a -c:v libx264 -preset medium -crf 18 -threads 6 -g 60 -pix_fmt yuv420p -colorspace bt709 -color_primaries bt709 -color_trc bt709 -color_range tv "${sound[@]}" "$web"
