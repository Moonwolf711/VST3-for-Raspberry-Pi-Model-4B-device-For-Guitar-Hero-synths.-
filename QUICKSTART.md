# Quick Start - RNBO Guitar Pedals VST3

This is a condensed guide to get you up and running quickly.

## 1. Export from Max/MSP (on your computer)

```
Max/MSP → Open patch → RNBO Export → C++ Source Code
```

## 2. Copy RNBO Export

```bash
# Copy your export to this repo
cp -r /path/to/rnbo/export/* ./rnbo_export/
```

## 3. Setup VST3 SDK

```bash
./scripts/setup_vst3_sdk.sh
```

## 4. Build

**On Raspberry Pi:**
```bash
./scripts/build_for_rpi.sh
```

**Or manually:**
```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release -DBUILD_FOR_RPI4=ON
make -j4
```

## 5. Install

```bash
sudo mkdir -p /usr/local/lib/vst3
sudo cp -r build-rpi/RNBOGuitarPedals.vst3 /usr/local/lib/vst3/
```

## 6. Test

```bash
# Install a VST3 host
sudo apt-get install carla

# Launch and load plugin
carla
```

## Important Notes

- **Generate UIDs**: Edit `source/plugin_ids.h` with unique GUIDs from https://www.guidgenerator.com/
- **Customize**: Edit `source/CMakeLists.txt` for plugin name, vendor, etc.
- **Performance**: Run `echo performance | sudo tee /sys/devices/system/cpu/cpu*/cpufreq/scaling_governor`

See README.md for detailed instructions and troubleshooting.
