#!/bin/bash

# RNBO Launch Script for Raspberry Pi
# Launches RNBO patches with optimal settings for low latency

set -e

# Configuration
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="$SCRIPT_DIR/../builds"
PATCH_NAME="${1:-phaseshaping_supersaw}"  # Default to phaseshaping_supersaw
BINARY_PATH="$BUILD_DIR/$PATCH_NAME/build/bin/rnbo_$PATCH_NAME"

# Colors
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m'

# Function to check if running on Raspberry Pi
check_raspberry_pi() {
    if ! grep -q "Raspberry Pi" /proc/device-tree/model 2>/dev/null && ! grep -q "Raspberry Pi" /proc/cpuinfo; then
        echo -e "${YELLOW}Warning: Not running on Raspberry Pi. Performance may vary.${NC}"
    fi
}

# Function to set real-time priority
set_realtime_priority() {
    local pid=$1

    # Check if we can set real-time priority (requires sudo)
    if sudo -n chrt -f 99 $pid 2>/dev/null; then
        echo -e "${GREEN}✓ Set real-time priority for PID $pid${NC}"
    else
        echo -e "${YELLOW}⚠ Could not set real-time priority. Run with sudo for better performance.${NC}"
    fi
}

# Function to check audio devices
check_audio_devices() {
    echo -e "${BLUE}Checking audio devices...${NC}"

    # Check for JACK
    if command -v jackd &> /dev/null; then
        echo "JACK audio server found"
    else
        echo -e "${YELLOW}JACK not found. Installing...${NC}"
        sudo apt-get update && sudo apt-get install -y jackd2
    fi

    # Check for USB audio interface
    if arecord -l | grep -q "USB Audio"; then
        echo -e "${GREEN}✓ USB Audio interface detected${NC}"
        AUDIO_DEVICE="hw:1,0"
    else
        echo -e "${YELLOW}⚠ USB Audio interface not found. Using default.${NC}"
        AUDIO_DEVICE="hw:0,0"
    fi

    echo -e "${BLUE}Using audio device: $AUDIO_DEVICE${NC}"
}

# Function to start JACK server
start_jack_server() {
    echo -e "${BLUE}Starting JACK audio server...${NC}"

    # Kill any existing JACK instances
    killall jackd 2>/dev/null || true

    # Start JACK with low latency settings
    jackd -R -P 99 -d alsa -d hw:1 -p 128 -n 2 -r 48000 &
    JACK_PID=$!

    # Wait for JACK to start
    sleep 2

    # Set real-time priority
    set_realtime_priority $JACK_PID

    echo -e "${GREEN}✓ JACK server started (PID: $JACK_PID)${NC}"
}

# Function to launch RNBO patch
launch_rnbo_patch() {
    echo -e "${BLUE}Launching RNBO patch: $PATCH_NAME${NC}"

    # Check if binary exists
    if [ ! -f "$BINARY_PATH" ]; then
        echo -e "${RED}Error: Binary not found at $BINARY_PATH${NC}"
        echo "Please run build_all_patches.sh first"
        exit 1
    fi

    # Launch with optimal settings
    cd "$(dirname "$BINARY_PATH")"

    # Set CPU governor to performance
    sudo cpufreq-set -g performance 2>/dev/null || true

    # Launch RNBO with real-time priority
    chrt -f 98 "$BINARY_PATH" \
        --input hw:1,0 \
        --output hw:1,0 \
        --osc-in 8000 \
        --osc-out 9000 \
        --sample-rate 48000 \
        --buffer-size 128 &
    RNBO_PID=$!

    # Set real-time priority
    set_realtime_priority $RNBO_PID

    echo -e "${GREEN}✓ RNBO patch launched (PID: $RNBO_PID)${NC}"
    echo -e "${GREEN}✓ OSC control available on port 8000${NC}"
    echo -e "${GREEN}✓ OSC feedback available on port 9000${NC}"
}

# Function to monitor performance
monitor_performance() {
    echo -e "${BLUE}Monitoring performance... (Press Ctrl+C to stop)${NC}"

    # Monitor CPU usage, temperature, and latency
    while true; do
        echo -e "${BLUE}=== Performance Stats ==="${NC}
        echo "CPU Usage: $(top -bn1 | grep "Cpu(s)" | sed "s/.*, *\([0-9.]*\)%* id.*/\1/" | awk '{print 100 - $1"%"}')"
        echo "Temperature: $(vcgencmd measure_temp 2>/dev/null | cut -d'=' -f2 || echo 'N/A')"
        echo "Memory: $(free | awk 'NR==2{printf "%.1f%%", $3*100/$2 }')"
        echo "Processes: $(pgrep -f rnbo | wc -l) RNBO processes running"
        echo ""
        sleep 5
    done
}

# Function to cleanup on exit
cleanup() {
    echo -e "${YELLOW}Cleaning up...${NC}"

    # Kill RNBO processes
    pkill -f rnbo_ 2>/dev/null || true

    # Kill JACK server
    killall jackd 2>/dev/null || true

    # Reset CPU governor
    sudo cpufreq-set -g ondemand 2>/dev/null || true

    echo -e "${GREEN}✓ Cleanup completed${NC}"
    exit 0
}

# Main execution
main() {
    echo -e "${GREEN}🎵 RNBO Patch Launcher for Raspberry Pi${NC}"
    echo "Patch: $PATCH_NAME"
    echo "Audio Device: $AUDIO_DEVICE"
    echo ""

    # Set up signal handlers
    trap cleanup SIGINT SIGTERM

    # Check environment
    check_raspberry_pi

    # Check audio devices
    check_audio_devices

    # Start JACK server
    start_jack_server

    # Launch RNBO patch
    launch_rnbo_patch

    echo ""
    echo -e "${GREEN}🚀 Launch complete!${NC}"
    echo "RNBO patch is running with:"
    echo "  - Real-time audio priority"
    echo "  - OSC control on port 8000"
    echo "  - Low latency buffer settings"
    echo ""
    echo "Connect your Guitar Hero controller and start playing!"
    echo ""

    # Monitor performance in background
    monitor_performance &
    MONITOR_PID=$!

    # Wait for user interrupt
    wait $RNBO_PID
}

# Run main function with all arguments
main "$@"