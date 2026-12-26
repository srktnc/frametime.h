# Contributing to frametime.h

Include a small reproducer and the expected result with each bug report. Replace private assets with synthetic examples. Keep public API changes documented and add a regression test.

Run from the repository root with C99 installed.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Pull requests run the same checks on Linux, macOS and Windows.
