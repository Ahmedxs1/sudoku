#!/bin/bash

mkdir -p build_t
cd build_t || exit 1

gcc ../test/test.c -o test \
    -I../external/raylib/src \
    -L../external/raylib/build/raylib \
    -lraylib -lGL -lm -lpthread -ldl -lrt -lX11 && \
./test