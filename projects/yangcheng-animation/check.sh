#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p cache
node src/vector.cjs
g++ src/check.cpp -std=c++17 -O1 -fopenmp -ffast-math -march=native -Wno-narrowing -o cache/check
cache/check
