#!/bin/sh
set -e
cd "$(dirname "$0")"
mkdir -p bin results
g++ -O2 -std=c++17 -pthread lab8.cpp -o bin/lab8
./bin/lab8 | tee results/output.txt
