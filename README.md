# RNBO VST3 Plugin Development: Phaseshaping Supersaw & Pedalboard

**Project Goal:** Develop and deploy phaseshaping supersaw and RNBO pedalboard patches as both VST3 plugins for Ableton Live and embedded applications on Raspberry Pi Model B, with Guitar Hero controller integration.

## Project Structure

```
rnbo-vst3-patches/
├── patches/
│   ├── phaseshaping_supersaw.maxpat
│   └── Rnbo-Pedalboard.maxpat
├── exports/
│   ├── patch.export.json
│   └── patch.export.license
├── juce-wrapper/
│   ├── Source/
│   ├── CMakeLists.txt
│   └── JuceLibraryCode/
├── raspberry-pi/
│   ├── builds/
│   ├── scripts/
│   └── launch_rnbo.sh
├── web-interface/
│   ├── index.html
│   ├── rnbo-web.js
│   └── guitar-hero-mappings.js
└── docs/
    ├── parameter-mapping.md
    └── guitar-hero-guide.md
```

## Phase 1: RNBO to C++ Export Pipeline

### Export Configuration (from Max):
1. Open `patches/phaseshaping_supersaw.maxpat` in Max
2. Click RNBO sidebar → Export → C++ Source Code Export
3. Target: Raspberry Pi (ARM 64-bit)
4. Output: `raspberry-pi/builds/phaseshaping_supersaw/`

### Build Process:
```bash
# On Raspberry Pi (moonpie)
cd raspberry-pi/builds/phaseshaping_supersaw
mkdir build && cd build
cmake ..
make -j4
./rnbo_phaseshaping_supersaw
```

## Phase 2: JUCE VST3 Wrapper

The JUCE wrapper integrates both RNBO patches with dual-mode processing:

- **SUPERSAW_SYNTH**: Phase-shaping synthesis
- **GUITAR_PEDAL**: Guitar effects processing

### Key Parameters:
- `harmonicity` (1-10)
- `filter` (20-20000 Hz)
- `mod_index` (0-100)
- `saw_shape` (0-1)
- `overdrive` (0-1)
- `delay_time` (0-1000ms)
- `reverb_mix` (0-1)

## Phase 3: Raspberry Pi Deployment

### Using Existing Infrastructure:
- Directory: `~/rnbo-patches/`
- Audio interface: `hw:1,0`
- OSC control: Port 8000
- Guitar Hero bridge: `guitar_hero_rnbo_bridge.py`

## Phase 4: Guitar Hero Controller Integration

### Controller Mappings:
- **Green fret** → harmonicity (1-10)
- **Red fret** → filter (20-20000 Hz)
- **Yellow fret** → mod_index (0-100)
- **Blue fret** → saw_shape (0-1)
- **Orange fret** → detune (0-0.5)
- **Whammy bar** → continuous control
- **Strum bar** → trigger events
- **Tilt sensor** → filter cutoff modulation

## Quick Start

1. **Export RNBO patches** from Max to `exports/`
2. **Build C++ versions**: `./raspberry-pi/scripts/build_all_patches.sh`
3. **Build JUCE VST3**: `cd juce-wrapper && cmake -B build && cmake --build build --config Release`
4. **Deploy to Pi**: `scp -r raspberry-pi/builds/* moonwolf@moonpie:~/rnbo-patches/builds/`
5. **Start with Guitar Hero**: `ssh moonwolf@moonpie "~/start_rnbo_guitar_hero.sh"`

## Performance Requirements

- **Raspberry Pi CPU**: <40% usage
- **Audio latency**: <5ms round-trip
- **Thermal monitoring**: `vcgencmd measure_temp`
- **Real-time priority**: Set process priority for low latency

## Development Status

- ✅ Project structure initialized
- 🔄 RNBO export pipeline setup
- ⏳ JUCE VST3 wrapper implementation
- ⏳ Raspberry Pi deployment
- ⏳ Guitar Hero integration
- ⏳ Web interface development