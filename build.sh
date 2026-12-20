#!/bin/bash
set -e

cmake -S native -B build
cmake --build build
echo "BUILD OK"