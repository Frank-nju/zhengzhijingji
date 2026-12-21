#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p stills
ffmpeg -hide_banner -loglevel error -y -threads 4 -i cache/master4.mp4 -filter_threads 3 -vf "select='eq(n,20)+eq(n,121)+eq(n,161)+eq(n,209)+eq(n,245)+eq(n,286)+eq(n,336)+eq(n,368)+eq(n,412)+eq(n,468)+eq(n,496)+eq(n,537)+eq(n,588)+eq(n,635)+eq(n,675)+eq(n,722)+eq(n,760)+eq(n,800)+eq(n,850)+eq(n,884)+eq(n,928)+eq(n,977)+eq(n,1010)+eq(n,1056)+eq(n,1109)+eq(n,1288)',scale=in_color_matrix=bt709:out_color_matrix=bt601:out_range=full,format=yuvj444p" -fps_mode passthrough -frame_pts 1 -c:v mjpeg -q:v 2 -threads 2 'stills/f%04d.jpg'
