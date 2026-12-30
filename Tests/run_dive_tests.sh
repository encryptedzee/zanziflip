#!/bin/sh
set -eu
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
BUILD=$(mktemp -d)
trap 'rm -rf "$BUILD"' EXIT HUP INT TERM
"${CXX:-c++}" -std=c++17 -Wall -Wextra -Werror -pedantic \
    -I"$ROOT/Source/ZanziFlip/Public" \
    "$ROOT/Tests/test_dive_attempt.cpp" -o "$BUILD/test_dive_attempt"
"$BUILD/test_dive_attempt"
