#!/usr/bin/env bash

cflags=(
    -O3
    -Wall
    -Wextra
    -std=c99
    -pedantic
    -Ivendor/include
    -Isrc/emu_src
)

mkdir -p build

if command -v tcc >/dev/null 2>&1 && [ "${1-}" = "-s" ]; then
    cc=tcc
    cflags+=(-DSDL_DISABLE_IMMINTRIN_H)
elif command -v gcc >/dev/null 2>&1; then
    cc=gcc
elif command -v clang >/dev/null 2>&1; then
    cc=clang

else
    cc=cc
fi

link_flags=("-lSDL2")

if command -v sdl2-config >/dev/null 2>&1; then
    read -r -a sdl_cflags <<< "$(sdl2-config --cflags)"
    link_flags+=("${sdl_cflags[@]}")
fi

if [[ "$OSTYPE" == msys* ]]; then
    unset link_flags[0] # HACK: removing the invalid -lSDL2 flag that's before the -L
    link_flags+=(-Lvendor/lib/ "-Wl,-subsystem,console" -lshell32 -lSDL2main -lSDL2)
    out="./build/zinc.exe"
    test_out="./build/run_tests.exe"
    cp vendor/lib/SDL2.dll build/
elif [[ "$(uname -s)" == Linux ]]; then
    cflags+=("-D_POSIX_C_SOURCE=200809L")
    out="./build/zinc"
    test_out="./build/run_tests"
else
    out="./build/zinc"
    test_out="./build/run_tests"
fi

obj_files=()

while IFS= read -r -d '' f; do
    object="./build/$(basename "${f%.c}.o")"

    "$cc" "${cflags[@]}" -Isrc/ -c "$f" -o "$object"

    echo "$f -> $object"
    obj_files+=("$object")
done < <(find ./src/ -type f -name '*.c' -print0)

"$cc" "${cflags[@]}" "${obj_files[@]}" "${link_flags[@]}" -o "$out"
echo "Compiled main app -> $out"

"$cc" "${cflags[@]}" \
    tests.c \
    src/emu_src/*.c \
    "${link_flags[@]}" \
    -o "$test_out"
"$cc" "${cflags[@]}" \
    tests.c \
    src/emu_src/*.c \
    "${link_flags[@]}" \
    -o "$test_out"

echo "Compiled test suite -> $test_out"

cp fontAtlas.bmp ./build/
cp colrAtlas.bmp ./build/

cd build
rm *.o 
cd ..
