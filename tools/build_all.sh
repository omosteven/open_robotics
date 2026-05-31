#!/bin/zsh

set -e

PROJECT_ROOT="$(cd "$(dirname "$0")/.." && pwd)"

OUTPUT_DIR="$PROJECT_ROOT/firmware_build"
mkdir -p "$OUTPUT_DIR"

echo "Building ALL modules..."

# MODULES=("leg" "arm" "head" "torso")
MODULES=("leg")

for MODULE in "${MODULES[@]}"; do
    echo ""
    echo "============================"
    echo "Building $MODULE"
    echo "============================"

    BUILD_DIR="$PROJECT_ROOT/modules/$MODULE/build"

    mkdir -p "$BUILD_DIR"

    cmake -S "$PROJECT_ROOT/modules/$MODULE" \
          -B "$BUILD_DIR" \
          -D CMAKE_C_COMPILER=/usr/local/bin/arm-none-eabi-gcc \
          -D CMAKE_CXX_COMPILER=/usr/local/bin/arm-none-eabi-g++

    cmake --build "$BUILD_DIR" -j8

    echo "Copying $MODULE UF2..."
    cp "$BUILD_DIR"/*.uf2 "$OUTPUT_DIR/$MODULE.uf2"

done

echo ""
echo "ALL BUILDS COMPLETE → firmware_build/"