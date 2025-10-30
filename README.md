# VST3 for Raspberry Pi Model 4B - Guitar Hero Synths

VST3 for Guitar Hero Synth standalone device running on Raspberry Pi 4B.

## RNBO Shared Object Compilation

This project provides a streamlined build system for compiling RNBO (Cycling '74) exports into optimized shared objects (.so files) for Raspberry Pi 4B.

### Features

- **Optimized for Raspberry Pi 4B**: ARM Cortex-A72 CPU optimizations, NEON SIMD support
- **Automatic Build System**: CMake-based with auto-discovery of RNBO exports
- **Fast Compilation**: Multi-core build support
- **Easy Deployment**: Install directly to system library paths

### Prerequisites

#### On Raspberry Pi 4B

```bash
sudo apt update
sudo apt install -y build-essential cmake git
sudo apt install -y libasound2-dev libjack-jackd2-dev
```

#### On Development Machine

- Max/MSP 8+ with RNBO
- Your RNBO patch ready for export

### Quick Start

#### 1. Export Your RNBO Patch

In Max/MSP:
1. Open your RNBO patch
2. Click the `rnbo~` object
3. Select **Export → C++ Source Code**
4. Choose export settings:
   - Target: Generic C++
   - Format: Source Code
5. Save the generated files

#### 2. Add Exports to Project

```bash
# Clone this repository
git clone <repository-url>
cd VST3-for-Raspberry-Pi-Model-4B-device-For-Guitar-Hero-synths.-

# Copy your RNBO exported .cpp files to rnbo-export/
cp /path/to/YourPatch.cpp rnbo-export/
```

#### 3. Build on Raspberry Pi

```bash
# Run the build script
./scripts/build.sh

# Or build manually
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)
```

#### 4. Install (Optional)

```bash
cd build
sudo make install
sudo ldconfig
```

### Project Structure

```
.
├── CMakeLists.txt           # Main build configuration
├── build/                   # Build output directory
│   └── lib/                 # Compiled .so files
├── rnbo-export/             # Place RNBO C++ exports here
│   └── README.md            # Export instructions
├── scripts/
│   └── build.sh             # Build automation script
├── src/                     # Host application source (optional)
└── README.md                # This file
```

### Build System Details

#### CMake Configuration

The build system automatically:
- Detects all `.cpp` files in `rnbo-export/`
- Creates a shared library for each RNBO export
- Applies Raspberry Pi 4B optimizations:
  - `-march=armv8-a -mtune=cortex-a72`
  - `-mfpu=neon-fp-armv8 -mfloat-abi=hard`
  - `-O3 -ffast-math -ftree-vectorize`

#### Build Script Options

```bash
# Debug build
./scripts/build.sh Debug

# Release build (default)
./scripts/build.sh Release
```

### Using the Compiled Libraries

Once compiled, your RNBO patches are available as shared objects:

```bash
# Libraries are located in
build/lib/libYourPatch.so

# If installed system-wide
/usr/local/lib/libYourPatch.so
```

You can load these libraries dynamically in your C++ host application using `dlopen()` or link against them during compilation.

### Performance Optimization

The build system is configured for maximum performance on Raspberry Pi 4B:

- **CPU**: Optimized for ARM Cortex-A72 quad-core
- **SIMD**: NEON FP/ASIMD instructions enabled
- **FPU**: Hardware floating-point (hard float ABI)
- **Compiler**: -O3 optimization with fast-math

### Troubleshooting

#### Build Fails with "No RNBO files found"

- Ensure `.cpp` files are in `rnbo-export/` directory
- Check that files are valid RNBO C++ exports

#### Compilation Errors

- Update your system: `sudo apt update && sudo apt upgrade`
- Install missing dependencies: `sudo apt install build-essential cmake`

#### Runtime Issues

- Run `sudo ldconfig` after installation
- Check library path: `export LD_LIBRARY_PATH=/usr/local/lib:$LD_LIBRARY_PATH`

### Development Notes

- Each RNBO export becomes a separate `.so` file
- Libraries are named as `lib<PatchName>.so`
- Multiple patches can be built simultaneously
- Cross-compilation support can be added via CMake toolchain files

### Guitar Hero Synth Application

This project is designed to work with Guitar Hero controllers as MIDI input devices for standalone synthesizer applications on Raspberry Pi 4B.

### License

See LICENSE file for details.

### Contributing

Contributions welcome! Please submit pull requests or open issues for bugs and feature requests.

### Resources

- [RNBO Documentation](https://rnbo.cycling74.com/)
- [Raspberry Pi Documentation](https://www.raspberrypi.org/documentation/)
- [CMake Documentation](https://cmake.org/documentation/)
