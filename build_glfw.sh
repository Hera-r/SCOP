#!/bin/bash
set -e

if [ ! -d glfw ]; then
	git clone --depth 1 --branch 3.4 https://github.com/glfw/glfw.git
fi
cd glfw

cmake -S . -B build -DGLFW_BUILD_WAYLAND=OFF -DGLFW_BUILD_EXAMPLES=OFF -DGLFW_BUILD_TESTS=OFF -DGLFW_BUILD_DOCS=OFF
cmake --build build
