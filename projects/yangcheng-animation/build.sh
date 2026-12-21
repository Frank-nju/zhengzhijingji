#!/bin/bash
set -euo pipefail
mkdir -p cache
g++ src/world.cpp -std=c++17 -o world -O3 -fopenmp -ffast-math -march=native -Wno-narrowing
