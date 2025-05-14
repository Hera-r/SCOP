#!/bin/bash

git clone https://github.com/glfw/glfw.git
cd glfw || exit 1

rm -rf build

cmake -S . -B build -DGLFW_BUILD_WAYLAND=OFF -DGLFW_BUILD_X11=ON

cmake --build build

