# Parallel N-body simulation

Coursework exploring an all-pairs N-body simulation in C, with a sequential implementation and an OpenMP implementation. Historical course materials and results are retained.

## Contents

- `C/nbody.c`: sequential simulation.
- `C/nbody_parallel.c`: parallel simulation.
- `C/Makefile`: build rules for both simulations.
- `C/compare_output.c` and `C/compare.py`: comparison utilities; see limitations below.
- `C/test_script.bat` and `C/process_results.py`: historical Windows benchmark workflow.
- `C/dataset_*`: supplied datasets; names ending in `_byte` use a different format.
- `results/historical/`: historical CSV files and simulation outputs.
- `docs/`: course documentation and original supporting materials.

## Build and run

The current implementations depend on Windows-specific binary I/O functions. The existing Makefile expects a Windows GCC environment with OpenMP and Make. From the `C` directory, the intended build command is `make`.

The simulations read a seekable binary file from standard input and write binary results to standard output. The parallel executable accepts a thread count as its first argument and defaults to four threads. Input records are expected to contain six native `float` values per body: position (x, y, z) and velocity (vx, vy, vz). The existing readers expect datasets without the `_byte` suffix.

On Windows, run from `C` using Command Prompt after building:

```bat
nbody.exe < dataset_4096 > output-sequential.bin
nbody_parallel.exe 4 < dataset_4096 > output-parallel.bin
```

The build and integration tests were run with MSYS2 UCRT64 GCC 16.2.0 on Windows. Build from source rather than relying on checked-in executables. The historical executables remain tracked and a build in `C/` will overwrite them; build a copy of the sources in a separate directory until they are reviewed.

To run the integration tests with Python 3, build `nbody.exe`, `nbody_parallel.exe` and `compare_output.exe` in a separate directory, then run `python tests/test_simulation.py PATH_TO_BUILD_DIRECTORY` from the repository root. The suite checks invalid inputs, comparison failures, and sequential/parallel agreement on a small example and the supplied 4,096-body dataset.

## Known limitations

- The programs now use the same wall-clock timer and force calculation, but their data layouts differ. Historical timings were collected with different clocks and do not isolate parallel scaling.
- Both comparison tools reject incomplete records and non-finite values. `python compare.py first.bin second.bin 1e-6` compares float32 components with an absolute tolerance. The C comparator uses a fixed tolerance of 1e-6.
- File format portability, dataset provenance, authorship and redistribution permissions have not been established.

Historical performance reports are retained as coursework, not independently reproduced results. No license is currently specified.

## AI assistance

The 2026 maintenance update used AI-generated code and documentation (A4), including input validation, comparison and timing changes. The owner should independently explain and trace the changes before claiming mastery. See `docs/assistance.md`.
