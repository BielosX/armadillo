cc := env("CC", "clang")

fmt:
    clang-format --verbose \
        --style=LLVM \
        --sort-includes \
        -i src/*.c include/*.h test/*.c

build:
    cmake -D CMAKE_C_COMPILER="{{cc}}" -B build
    cmake --build build --target ArmadilloLib
    cp build/compile_commands.json {{justfile_directory()}}

test:
    cmake -D CMAKE_C_COMPILER="{{cc}}" -B build
    cmake --build build --target BuildTest
    cmake --build build --target test
    cp build/compile_commands.json {{justfile_directory()}}

clean:
    cmake --build build --target clean
