# RNBO Export Directory

Place your RNBO C++ exports here for compilation into shared objects (.so files).

## How to Export from RNBO

1. **Open your patch in Max/MSP with RNBO**
   - Create or open your RNBO patch

2. **Export to C++ Source Code**
   - Click on the `rnbo~` object in your Max patch
   - Select "Export" from the RNBO sidebar
   - Choose **"C++ Source Code Export"**
   - Configure export settings:
     - Target: Generic C++
     - Format: Source Code

3. **Copy the exported files**
   - RNBO will generate a `.cpp` file (and possibly `.h` files)
   - Copy all generated files to this directory (`rnbo-export/`)

4. **Build**
   - Run `./scripts/build.sh` from the project root
   - The build system will automatically detect and compile all `.cpp` files in this directory

## Example Structure

After exporting a patch named "MySynth", this directory should contain:
```
rnbo-export/
├── MySynth.cpp
├── MySynth.h (if generated)
└── README.md (this file)
```

## Notes

- Each `.cpp` file will be compiled into a separate `.so` (shared object) file
- The compiled libraries will be placed in `build/lib/`
- Multiple RNBO exports can coexist in this directory
- The build system automatically handles dependencies

## Optimization for Raspberry Pi 4

The build system is configured with:
- ARM Cortex-A72 optimizations
- NEON SIMD support
- Fast math optimizations
- Proper floating-point ABI (hard float)

This ensures maximum performance on your Raspberry Pi 4B device.
