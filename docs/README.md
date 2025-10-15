# RNBO VST3 Plugin Development Guide

## 🎵 Complete Guitar Hero Synth System

This project implements a complete audio synthesis and effects system using Cycling '74 RNBO, deployed as both VST3 plugins and standalone Raspberry Pi applications with Guitar Hero controller integration.

## 📋 Table of Contents

- [Quick Start](#quick-start)
- [System Architecture](#system-architecture)
- [RNBO Export Pipeline](#rnbo-export-pipeline)
- [JUCE VST3 Wrapper](#juce-vst3-wrapper)
- [Raspberry Pi Deployment](#raspberry-pi-deployment)
- [Guitar Hero Integration](#guitar-hero-integration)
- [Web Control Interface](#web-control-interface)
- [Performance Optimization](#performance-optimization)
- [Troubleshooting](#troubleshooting)

## 🚀 Quick Start

### 1. Prerequisites

- **Max/MSP** with RNBO (for patch export)
- **Raspberry Pi Model B** (moonpie) with USB audio interface
- **Guitar Hero controller** (USB connection)
- **JUCE 7.x** (for VST3 wrapper)
- **CMake 3.15+** (for builds)

### 2. RNBO Export from Max

1. Open your patches in Max:
   ```bash
   # phaseshaping_supersaw.maxpat
   # Rnbo-Pedalboard.maxpat
   ```

2. Export each patch via RNBO sidebar:
   - **Export** → **C++ Source Code Export**
   - Target: **Raspberry Pi (ARM 64-bit)**
   - Output: `exports/` directory

3. Copy export files:
   ```bash
   cp ~/Documents/RNBO/exports/* exports/
   ```

### 3. Build Everything

```bash
# Initialize project (BMAD protocol)
npm run init:bmad

# Build Raspberry Pi binaries
npm run build:raspberry-pi

# Build JUCE VST3 plugin
npm run build:juce

# Build web interface
npm run build:web
```

### 4. Deploy to Raspberry Pi

```bash
# Copy builds to your Pi (moonpie)
npm run deploy:pi

# SSH to your Pi and launch
ssh moonwolf@moonpie
cd ~/rnbo-patches
./scripts/launch_rnbo.sh phaseshaping_supersaw
```

### 5. Start Guitar Hero Bridge

```bash
# On your development machine
npm run test:controller

# Or on Raspberry Pi
python3 scripts/guitar_hero_rnbo_bridge.py
```

### 6. Open Web Interface

```bash
# Serve web interface
npm run test:web

# Open http://localhost:8080 in your browser
```

## 🏗️ System Architecture

```
┌─────────────────────────────────────────────────────────────┐
│                    Max/MSP + RNBO                          │
│  ┌─────────────────┐  ┌─────────────────┐                 │
│  │   phaseshaping  │  │  Rnbo-          │                 │
│  │   _supersaw     │  │  Pedalboard     │                 │
│  └─────────────────┘  └─────────────────┘                 │
└─────────────────┬───────────────────────────────────────────┘
                  │ RNBO Export Pipeline
                  ▼
┌─────────────────────────────────────────────────────────────┐
│                    Build System                             │
│  ┌─────────────┐  ┌─────────────┐  ┌─────────────┐        │
│  │  CMake      │  │   JUCE      │  │  Python     │        │
│  │  Build      │  │   VST3      │  │  Scripts    │        │
│  └─────────────┘  └─────────────┘  └─────────────┘        │
└─────────────────┬───────────────────────────────────────────┘
                  │ Cross-Platform Deployment
                  ▼
┌─────────────────────────────────────────────────────────────┐
│                 Runtime Environments                        │
│  ┌─────────────┐  ┌─────────────┐  ┌─────────────┐        │
│  │   Ableton   │  │  Raspberry  │  │  Web        │        │
│  │    Live     │  │     Pi      │  │  Browser    │        │
│  │   (VST3)    │  │  (Standalone│  │  (WebAudio) │        │
│  └─────────────┘  └─────────────┘  └─────────────┘        │
└─────────────────────────────────────────────────────────────┘
```

## 🔧 RNBO Export Pipeline

### Export Configuration

The system expects these RNBO patch exports:

#### phaseshaping_supersaw.maxpat
```javascript
// Required parameters:
inlets: {
  harmonicity: { min: 1, max: 10, default: 1 },
  filter: { min: 20, max: 20000, default: 12000 },
  mod_index: { min: 0, max: 100, default: 0 },
  saw_shape: { min: 0, max: 1, default: 1 }
}

// Required inlets:
rnbo_inlet("midi", "MIDI input for polyphony")
rnbo_inlet("audio", "Audio input (for pedal mode)")
```

#### Rnbo-Pedalboard.maxpat
```javascript
// Required parameters:
inlets: {
  overdrive: { min: 0, max: 1, default: 0 },
  delay_time: { min: 0, max: 1000, default: 250 },
  reverb_mix: { min: 0, max: 1, default: 0.3 }
}
```

### Export Process

1. **Open patch in Max**
2. **RNBO Sidebar** → **Export**
3. **C++ Source Code Export**
4. **Target Platform**: Raspberry Pi (ARM 64-bit)
5. **Output Directory**: `exports/`

## 🎛️ JUCE VST3 Wrapper

### Architecture

The JUCE wrapper provides dual-mode operation:

```cpp
class RNBOAudioProcessor {
private:
    RNBOEngine rnboEngine;
    ParameterManager parameterManager;
    GuitarHeroBridge guitarHeroBridge;

    enum ProcessMode {
        SUPERSAW_SYNTH,
        GUITAR_PEDAL
    };
};
```

### Parameter Mapping

#### SuperSaw Mode
- **Green Fret (304)** → Harmonicity (1-10)
- **Red Fret (305)** → Filter (20-20000 Hz)
- **Yellow Fret (307)** → Mod Index (0-100)
- **Blue Fret (308)** → Saw Shape (0-1)
- **Orange Fret (309)** → Detune (0-0.5)

#### Pedal Mode
- **Green Fret (304)** → Overdrive (0-1)
- **Red Fret (305)** → Delay Time (0-1000ms)
- **Yellow Fret (307)** → Reverb Mix (0-1)

## 🍓 Raspberry Pi Deployment

### Your Existing Infrastructure

The system integrates with your current setup:

```bash
# Your existing directory structure
~/rnbo-patches/
├── patches/           # Max patches
├── exports/           # RNBO exports
├── builds/            # Compiled binaries
└── scripts/           # Launch scripts
```

### Audio Configuration

```bash
# Your USB audio interface (hw:1,0)
rnbo run patch.export.json --input hw:1,0 --output hw:1,0

# With OSC control
rnbo run patch.export.json --osc-in 8000 --osc-out 9000
```

### Performance Optimization

- **CPU Governor**: Performance mode
- **Real-time Priority**: `chrt -f 99`
- **Buffer Size**: 128 samples
- **Sample Rate**: 48kHz
- **Target Latency**: <5ms

## 🎸 Guitar Hero Integration

### Controller Mapping

```
┌─────────────────────────────────────┐
│           Guitar Hero Controller    │
├─────────────────────────────────────┤
│  ○ ○ ○ ○ ○   ◄── Whammy Bar        │
│  ① ② ③ ④ ⑤                        │
│ Green Red Yellow Blue Orange Frets  │
│                                     │
│  ┌─────┐  ┌─────┐                   │
│  │  ▲  │  │  ▼  │  Strum Bar        │
│  └─────┘  └─────┘                   │
└─────────────────────────────────────┘
```

### OSC Communication

```python
# Button mappings
button_map = {
    304: ('/harmonicity', 1, 10),    # Green fret
    305: ('/filter', 20, 20000),     # Red fret
    307: ('/mod_index', 0, 100),     # Yellow fret
    308: ('/saw_shape', 0, 1),       # Blue fret
    309: ('/detune', 0, 0.5),        # Orange fret
}

# Strum events
def handle_strum(direction, velocity):
    if direction == "up":
        rnbo.send_message('/velocity', velocity * 127)
        rnbo.send_message('/trigger', 1)
```

## 🌐 Web Control Interface

### Features

- **Dual Mode Interface**: SuperSaw and Pedal controls
- **Real-time Parameter Display**: Live value feedback
- **Guitar Hero Visualization**: Button states and whammy bar
- **Performance Monitoring**: CPU, memory, latency display
- **Responsive Design**: Works on tablets and desktops

### OSC/WebSocket Integration

```javascript
// WebSocket connection for real-time control
const websocket = new WebSocket('ws://localhost:8080');

websocket.onmessage = (event) => {
    const message = JSON.parse(event.data);
    // Update UI with RNBO feedback
};

// OSC fallback for demo purposes
oscClient.send('/parameter', value);
```

## ⚡ Performance Optimization

### Raspberry Pi Tuning

```bash
# Set performance governor
sudo cpufreq-set -g performance

# Disable HDMI (if not using display)
sudo /opt/vc/bin/tvservice -o

# Set real-time priority
chrt -f 99 ./rnbo_binary

# Monitor performance
htop
vcgencmd measure_temp
```

### Audio Latency Optimization

- **Buffer Size**: 128 samples (2.67ms @ 48kHz)
- **JACK Period**: 2 periods
- **USB Audio**: hw:1,0 (your interface)
- **Thread Priority**: SCHED_FIFO

## 🔧 Development Workflow

### BMAD Protocol Integration

The project follows the BMAD development protocol:

1. **Pre-MP (Analysis)**: Understand requirements and constraints
2. **PMP (Planning)**: Design architecture and interfaces
3. **EMP (Enhancement)**: Implement features with error handling
4. **VET (Verification)**: Test cross-platform compatibility

### Build Pipeline

```bash
# Full BMAD cycle
npm run bmad:full

# Individual phases
npm run pre-mp:analyze   # Understanding
npm run pmp:plan        # Planning
npm run emp:enhance     # Enhancement
npm run vet:verify      # Verification
```

## 🚨 Troubleshooting

### Common Issues

#### RNBO Export Problems
- **Issue**: Export fails with "C++ compilation error"
- **Solution**: Check Max console for RNBO errors, ensure all patch objects are RNBO-compatible

#### Raspberry Pi Audio Issues
- **Issue**: No audio output
- **Solution**: Check `aplay -l`, verify USB audio interface is connected to `hw:1,0`

#### Guitar Hero Controller Not Detected
- **Issue**: Controller not found by Python script
- **Solution**: Check `lsusb`, ensure controller is in the correct USB mode

#### VST3 Plugin Not Loading in Ableton
- **Issue**: Plugin doesn't appear in Ableton browser
- **Solution**: Check VST3 installation path, restart Ableton

### Performance Issues

#### High CPU Usage
```bash
# Check what's using CPU
top

# Set real-time priority
sudo chrt -f 99 $(pgrep rnbo_binary)

# Check temperature
vcgencmd measure_temp
```

#### Audio Glitches/Xruns
```bash
# Check JACK status
jack_lsp

# Monitor xruns
jack_iodelay

# Adjust buffer size
jackd -R -d alsa -d hw:1 -p 256 -n 2 -r 48000
```

## 📚 API Reference

### OSC Message Format

```javascript
// Parameter control
{
  address: "/harmonicity",
  value: 5.5
}

// Guitar Hero events
{
  address: "/fret_green",
  value: 1  // pressed
}

{
  address: "/strum_up",
  value: 0.8  // velocity
}
```

### WebSocket Protocol

```javascript
// RNBO feedback
{
  type: "parameter_change",
  parameter: "filter",
  value: 12500,
  timestamp: 1642872634.123
}

{
  type: "performance_stats",
  cpu: 25,
  memory: 45,
  latency: 3.2
}
```

## 🤝 Contributing

1. Follow BMAD protocol for all changes
2. Test on both VST3 and Raspberry Pi targets
3. Update documentation for new features
4. Ensure Guitar Hero compatibility
5. Maintain performance standards

## 📄 License

MIT License - see LICENSE file for details.

---

**Built with ❤️ for the Guitar Hero + Synth community**