# RNBO Guitar Pedals VST3 for Raspberry Pi 4B

A VST3 audio plugin built from RNBO (Cycling '74) exported C++ code, optimized for Raspberry Pi 4B. This project enables you to turn your Max/MSP RNBO guitar pedal patches into standalone VST3 plugins that can run on low-latency audio systems on Raspberry Pi.

## Features

- **RNBO Integration**: Seamlessly wraps RNBO-exported C++ code in a VST3 plugin
- **Raspberry Pi Optimized**: ARM NEON optimizations for Cortex-A72 processor
- **Low Latency**: Optimized for real-time audio processing on embedded systems
- **Cross-Platform**: Build natively on Raspberry Pi or cross-compile from Linux
- **VST3 Standard**: Compatible with any VST3 host application

## Prerequisites

### For RNBO Export (on your computer with Max/MSP):
- Max/MSP 8.5 or later
- RNBO package installed
- Your guitar pedal patch ready to export

### For Building on Raspberry Pi 4B:
```bash
sudo apt-get update
sudo apt-get install -y \
    build-essential \
    cmake \
    git \
    libasound2-dev \
    libx11-dev \
    libxrandr-dev \
    libxinerama-dev \
    libxcursor-dev \
    libfreetype6-dev
```

### For Cross-Compilation (optional):
```bash
sudo apt-get install g++-arm-linux-gnueabihf
```

## Quick Start Guide

### Step 1: Export Your RNBO Patch from Max/MSP

1. Open your `RNBO Guitar Pedals.maxpat` file in Max/MSP
2. Open the RNBO inspector/sidebar (if not already visible)
3. Click the **Export** button in RNBO
4. Select **"C++ Source Code Export"**
5. Configure export settings:
   - **Target**: C++ Source Code
   - **Export Name**: `GuitarPedals` (or your preferred name)
6. Click **Export** and save to a temporary location

The export will create a folder containing:
- `rnbo_source.cpp` - Main RNBO generated code
- `RNBO.h`, `RNBO.cpp` - RNBO runtime headers
- Other support files

### Step 2: Add Exported Code to Repository

1. Copy the entire RNBO export folder to this repository:
   ```bash
   cp -r /path/to/your/rnbo/export ./rnbo_export
   ```

2. Your directory structure should look like:
   ```
   VST3-for-Raspberry-Pi/
   ├── rnbo_export/
   │   ├── rnbo_source.cpp
   │   ├── RNBO.h
   │   ├── RNBO.cpp
   │   └── ... (other RNBO files)
   ├── source/
   ├── scripts/
   └── CMakeLists.txt
   ```

### Step 3: Download VST3 SDK

Run the setup script to download the Steinberg VST3 SDK:

```bash
./scripts/setup_vst3_sdk.sh
```

This will clone the VST3 SDK with all required submodules.

### Step 4: Build the Plugin

#### Option A: Build Natively on Raspberry Pi 4B

```bash
./scripts/build_for_rpi.sh
```

#### Option B: Build Manually

```bash
mkdir build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release -DBUILD_FOR_RPI4=ON
make -j4
```

#### Option C: Cross-Compile from Linux Host

```bash
# Requires ARM toolchain installed
./scripts/build_for_rpi.sh
```

### Step 5: Install on Raspberry Pi

```bash
sudo mkdir -p /usr/local/lib/vst3
sudo cp -r build-rpi/RNBOGuitarPedals.vst3 /usr/local/lib/vst3/
```

## Project Structure

```
.
├── CMakeLists.txt                 # Main CMake configuration
├── source/
│   ├── CMakeLists.txt            # Plugin build configuration
│   ├── plugin_ids.h              # VST3 plugin identifiers (UIDs)
│   ├── plugin_entry.cpp          # VST3 factory and plugin entry point
│   ├── rnbo_vst3_processor.h     # Audio processor header
│   ├── rnbo_vst3_processor.cpp   # Audio processor implementation
│   ├── rnbo_vst3_controller.h    # Parameter controller header
│   └── rnbo_vst3_controller.cpp  # Parameter controller implementation
├── scripts/
│   ├── setup_vst3_sdk.sh         # VST3 SDK download script
│   └── build_for_rpi.sh          # Raspberry Pi build script
├── rnbo_export/                  # Your RNBO exported code (not in repo)
└── vst3sdk/                      # VST3 SDK (downloaded by script)
```

## Configuration

### Customizing Plugin Metadata

Edit `source/CMakeLists.txt` to customize your plugin:

```cmake
set(PLUGIN_NAME "RNBOGuitarPedals")
set(PLUGIN_BUNDLE_NAME "RNBO Guitar Pedals")
set(PLUGIN_VENDOR "GuitarHero")
set(PLUGIN_URL "www.your-domain.com")
set(PLUGIN_EMAIL "info@your-domain.com")
```

### Generating Unique Plugin IDs

**IMPORTANT**: Before building your plugin, generate unique UIDs for your plugin in `source/plugin_ids.h`:

1. Visit https://www.guidgenerator.com/
2. Generate two new GUIDs
3. Replace the placeholder UIDs in `plugin_ids.h`:

```cpp
// Processor UID - Replace with your generated GUID
static const Steinberg::FUID kProcessorUID(0x12345678, 0x12345678, 0x12345678, 0x12345678);

// Controller UID - Replace with your generated GUID
static const Steinberg::FUID kControllerUID(0x87654321, 0x87654321, 0x87654321, 0x87654321);
```

## Testing Your Plugin

### VST3 Host Applications for Raspberry Pi

- **Carla**: Full-featured plugin host
  ```bash
  sudo apt-get install carla
  ```
- **Ardour**: Digital Audio Workstation
- **Reaper**: Professional DAW (has ARM build)

### Load Your Plugin

1. Launch your VST3 host
2. Scan for new plugins or refresh plugin list
3. Look for "RNBO Guitar Pedals" in the effects section
4. Load it on an audio track
5. Test with guitar input

## Optimization

The build is optimized for Raspberry Pi 4B with:
- **ARM Cortex-A72** CPU-specific optimizations (`-mcpu=cortex-a72`)
- **NEON SIMD** instructions for vector math (`-mfpu=neon-fp-armv8`)
- **Fast math** optimizations (`-ffast-math`)
- **O3 optimization** level

## Troubleshooting

### RNBO Export Issues

**Problem**: Can't find RNBO export function
- The VST3 wrapper expects `RNBO::createPatcherFactoryInstance()`
- After exporting, check your RNBO export for the actual factory function name
- Update `rnbo_vst3_processor.cpp` line ~140 if needed

### Build Issues

**Problem**: `RNBO.h not found`
- Ensure your RNBO export is in `rnbo_export/` directory
- Check that the path in `CMakeLists.txt` matches your export location

**Problem**: VST3 SDK errors
- Run `./scripts/setup_vst3_sdk.sh` again
- Ensure git submodules are initialized: `cd vst3sdk && git submodule update --init --recursive`

### Runtime Issues

**Problem**: Plugin doesn't appear in host
- Check plugin is in correct location: `/usr/local/lib/vst3/`
- Verify file permissions: `sudo chmod -R 755 /usr/local/lib/vst3/RNBOGuitarPedals.vst3`
- Rescan plugins in your VST3 host

**Problem**: Audio crackling/dropouts
- Reduce buffer size in your audio interface settings
- Check CPU usage - may need to optimize RNBO patch
- Ensure Raspberry Pi is in performance mode: `echo performance | sudo tee /sys/devices/system/cpu/cpu*/cpufreq/scaling_governor`

## Performance Tips for Raspberry Pi

1. **Use a real-time kernel** or enable RT scheduling
2. **Disable unnecessary services** to free CPU
3. **Use a low-latency audio interface** (USB audio with class-compliant drivers)
4. **Overclock safely** if needed (Pi 4 can handle it with cooling)
5. **Optimize your RNBO patch** - simpler patches = lower CPU usage

## RNBO Patch Guidelines

For best performance on Raspberry Pi:
- Avoid excessive oversampling
- Use efficient algorithms (biquad filters vs. convolution)
- Minimize parameter automation smoothing
- Test CPU usage in RNBO before exporting
- Consider sample rate (44.1kHz vs 48kHz)

## License

This template project structure is provided as-is for creating your own VST3 plugins from RNBO exports. Please ensure you comply with:
- Steinberg VST3 SDK License
- Cycling '74 RNBO License
- Your own audio processing code license

## Resources

- [RNBO Documentation](https://rnbo.cycling74.com/)
- [VST3 SDK Documentation](https://steinbergmedia.github.io/vst3_dev_portal/)
- [Raspberry Pi Audio Setup](https://wiki.linuxaudio.org/wiki/raspberrypi)
- [Real-time Audio on Linux](https://wiki.linuxaudio.org/wiki/system_configuration)

## Contributing

Feel free to submit issues or pull requests to improve this build system!

## Next Steps

After successfully building your first plugin:
1. Test thoroughly with your guitar setup
2. Optimize latency settings for your audio interface
3. Create multiple presets using your VST3 host
4. Consider adding a custom GUI (advanced)
5. Share your guitar pedal patches with the community!

---

**Built with**: Max/MSP RNBO | Steinberg VST3 SDK | Raspberry Pi 4B 
