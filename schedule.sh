#!/bin/bash
set -euo pipefail

CC="gcc"
CFLAGS=(-O2 -Wall -Wextra)
LIBS=(-lraylib -lGL -lm -lpthread -ldl -lrt -lX11)

SRCS=(main.c sched_ui.c fcfs.c sjf.c stcf.c rr.c)
OBJS=("${SRCS[@]/.c/.o}")
EXEC="scheduler"

# Handle: ./build.sh clean
if [[ "${1:-}" == "clean" ]]; then
    echo "Cleaning..."
    rm -f *.o "$EXEC"
    exit 0
fi

# Compile each C file into an object file
for src in "${SRCS[@]}"; do
    obj="${src%.c}.o"
    echo "Compiling $src -> $obj"
    "$CC" "${CFLAGS[@]}" -c "$src" -o "$obj"
done

# Link all object files into the final executable
echo "Linking $EXEC..."
"$CC" "${CFLAGS[@]}" "${OBJS[@]}" -o "$EXEC" "${LIBS[@]}"

echo "Build complete: ./$EXEC"
