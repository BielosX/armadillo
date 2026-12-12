cc := env("CC", "clang")

fmt:
    clang-format --verbose \
        --style=LLVM \
        --sort-includes \
        -i src/*.c include/*.h

build:
    cmake -D CMAKE_C_COMPILER="{{cc}}" -B build
    cmake --build build
    cp build/compile_commands.json {{justfile_directory()}}

clean:
    cmake --build build --target clean
