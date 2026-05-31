#!/bin/zsh

set -e

PROJECT_ROOT="$(cd "$(dirname "$0")/.." && pwd)"

MODULE="leg"
BUILD_DIR="$PROJECT_ROOT/modules/$MODULE/build"
OUTPUT_DIR="$PROJECT_ROOT/firmware_build"

mkdir -p "$BUILD_DIR"
mkdir -p "$OUTPUT_DIR"

echo "🦾 Building LEG firmware..."

cmake -S "$PROJECT_ROOT/modules/$MODULE" \
      -B "$BUILD_DIR" \
      -D CMAKE_C_COMPILER=/usr/local/bin/arm-none-eabi-gcc \
      -D CMAKE_CXX_COMPILER=/usr/local/bin/arm-none-eabi-g++ 

cmake --build "$BUILD_DIR" -j8

echo "📦 Copying output UF2..."

cp "$BUILD_DIR"/*.uf2 "$OUTPUT_DIR/leg.uf2"

echo "✅ LEG build complete → firmware_build/leg.uf2"