#!/usr/bin/env bash
# Rebuild the Rosemary macOS dumper using the local osxcross toolchain.
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
CROSS_HOME="${CROSS_HOME:-/tmp/darwin-cross}"
TOOLCHAIN="${CROSS_HOME}/darwin-clang-cross"

if [[ ! -x "${TOOLCHAIN}/bin/x86_64-apple-darwin24-clang" ]]; then
    echo "osxcross toolchain not found under ${CROSS_HOME}" >&2
    echo "See README_ROSEMARY.md for the cross-toolchain layout." >&2
    exit 1
fi

export PATH="${TOOLCHAIN}/bin:${CROSS_HOME}/LLVM-23.1.8-Linux-X64/bin:${PATH}"
export LD_LIBRARY_PATH="${CROSS_HOME}/compat:${TOOLCHAIN}/lib:${CROSS_HOME}/LLVM-23.1.8-Linux-X64/lib:${LD_LIBRARY_PATH:-}"
export OSXCROSS_HOST=x86_64-apple-darwin24
export OSXCROSS_TARGET_DIR="${TOOLCHAIN}"
export OSXCROSS_TARGET=darwin24
export OSXCROSS_SDK="${TOOLCHAIN}/SDK/MacOSX15.sdk"
export OSXCROSS_C_COMPILER=clang
export OSXCROSS_CXX_COMPILER=clang++
export OSXCROSS_LIBLTO_PATH="${CROSS_HOME}/LLVM-23.1.8-Linux-X64/lib"
export OSXCROSS_OSX_VERSION_MIN=13.3

cmake -S "${ROOT}" -B "${ROOT}/out/macos-release" -G Ninja \
    -DCMAKE_TOOLCHAIN_FILE="${TOOLCHAIN}/toolchain.cmake" \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_OSX_DEPLOYMENT_TARGET=13.3
cmake --build "${ROOT}/out/macos-release" -j"$(nproc)"
