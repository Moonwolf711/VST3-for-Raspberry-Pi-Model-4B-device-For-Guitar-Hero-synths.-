#!/usr/bin/env python3
"""
Guitar Hero Controller Bridge for RNBO Patches
Converts Guitar Hero controller input to OSC messages for RNBO patches

Author: RNBO VST3 Plugin Project
Date: 2024
"""

import time
import threading
import argparse
from pythonosc import udp_client, osc_server, dispatcher
from pythonosc.osc_message_builder import OscMessageBuilder
import evdev
from evdev import InputDevice, categorize, ecodes
import signal
import sys

class GuitarHeroRNBOBridge:
    def __init__(self, rnbo_host='127.0.0.1', rnbo_port=8000, listen_port=8001):
        """
        Initialize the Guitar Hero to RNBO bridge

        Args:
            rnbo_host (str): Host running RNBO patches
            rnbo_port (int): OSC input port for RNBO
            listen_port (int): OSC listen port for this bridge
        """
        self.rnbo_host = rnbo_host
        self.rnbo_port = rnbo_port
        self.listen_port = listen_port

        # OSC clients and servers
        self.rnbo_client = udp_client.SimpleUDPClient(rnbo_host, rnbo_port)
        self.dispatcher = dispatcher.Dispatcher()
        self.server = None

        # Guitar Hero controller
        self.controller = None
        self.controller_name = None

        # Button mappings for Guitar Hero controller
        self.button_map = {
            # Fret buttons
            304: ('/harmonicity', 1, 10),    # Green fret → harmonicity (1-10)
            305: ('/filter', 20, 20000),     # Red fret → filter (20-20000 Hz)
            307: ('/mod_index', 0, 100),     # Yellow fret → mod index (0-100)
            308: ('/saw_shape', 0, 1),       # Blue fret → saw shape (0-1)
            309: ('/detune', 0, 0.5),        # Orange fret → detune (0-0.5)

            # Strum bar
            310: ('/strum_up', None, None),  # Strum up trigger
            311: ('/strum_down', None, None), # Strum down trigger

            # Whammy bar (analog)
            'whammy': ('/whammy', 0, 1),     # Whammy bar (0-1)

            # Other controls
            312: ('/start', None, None),     # Start button
            313: ('/select', None, None),    # Select button
        }

        # Analog axis mappings
        self.axis_map = {
            16: 'whammy',  # Whammy bar axis
            17: 'tilt',    # Tilt sensor axis
        }

        # State tracking
        self.button_states = {}
        self.axis_states = {}
        self.running = False

        # Setup OSC handlers
        self.setup_osc_handlers()

    def setup_osc_handlers(self):
        """Set up OSC message handlers for RNBO feedback"""
        def handle_rnbo_feedback(address, *args):
            print(f"RNBO Feedback - {address}: {args}")

        # Register handlers for common RNBO feedback
        self.dispatcher.map("/rnbo/feedback/*", handle_rnbo_feedback)

    def find_guitar_hero_controller(self):
        """Find and connect to Guitar Hero controller"""
        print("🔍 Looking for Guitar Hero controller...")

        devices = [evdev.InputDevice(path) for path in evdev.list_devices()]

        for device in devices:
            if "Guitar Hero" in device.name or "RedOctane" in device.name:
                try:
                    self.controller = evdev.InputDevice(device.path)
                    self.controller_name = device.name
                    print(f"🎸 Found Guitar Hero controller: {self.controller_name}")
                    return True
                except:
                    continue

        print("❌ No Guitar Hero controller found")
        return False

    def start_osc_server(self):
        """Start OSC server for RNBO feedback"""
        try:
            self.server = osc_server.ThreadingOSCUDPServer(
                ('0.0.0.0', self.listen_port), self.dispatcher)
            server_thread = threading.Thread(target=self.server.serve_forever)
            server_thread.daemon = True
            server_thread.start()
            print(f"📡 OSC server listening on port {self.listen_port}")
            return True
        except Exception as e:
            print(f"❌ Failed to start OSC server: {e}")
            return False

    def send_osc_message(self, address, value):
        """Send OSC message to RNBO"""
        try:
            self.rnbo_client.send_message(address, value)
        except Exception as e:
            print(f"❌ Failed to send OSC message {address}: {e}")

    def handle_button_press(self, event):
        """Handle button press events"""
        button_code = event.code
        button_value = event.value

        if button_code in self.button_map:
            osc_path, min_val, max_val = self.button_map[button_code]

            if min_val is not None and max_val is not None:
                # Scale button value to parameter range
                if button_value > 0:
                    scaled_value = min_val + (button_value / 255.0) * (max_val - min_val)
                    self.send_osc_message(osc_path, scaled_value)
                    print(f"🎸 Button {button_code}: {osc_path} = {scaled_value:.3f}")
            else:
                # Trigger events
                if button_value > 0:
                    self.send_osc_message(osc_path, 1)
                    print(f"🎸 Button {button_code}: {osc_path} triggered")

    def handle_axis_motion(self, event):
        """Handle analog axis motion"""
        axis_code = event.code
        axis_value = event.value

        if axis_code in self.axis_map:
            axis_name = self.axis_map[axis_code]

            if axis_name == 'whammy':
                # Scale whammy bar (-32768 to 32767) to 0-1
                scaled_value = (axis_value + 32768) / 65536.0
                self.send_osc_message('/whammy', scaled_value)
                print(f"🎸 Whammy: {scaled_value:.3f}")

            elif axis_name == 'tilt':
                # Scale tilt sensor to degrees (-45 to 45)
                scaled_value = axis_value / 728.0  # Approximate scaling
                self.send_osc_message('/tilt', scaled_value)
                print(f"🎸 Tilt: {scaled_value:.1f}°")

    def handle_strum_with_velocity(self, strum_direction):
        """Handle strum events with velocity detection"""
        # For now, send fixed velocity. In a real implementation,
        # you'd measure the time between fret hits and strum
        velocity = 0.8  # Default velocity

        if strum_direction == 'up':
            self.send_osc_message('/strum_up', velocity)
            print(f"🎸 Strum Up: velocity = {velocity:.3f}")
        else:
            self.send_osc_message('/strum_down', velocity)
            print(f"🎸 Strum Down: velocity = {velocity:.3f}")

    def controller_worker(self):
        """Main controller input processing loop"""
        print("🎮 Starting Guitar Hero controller input processing...")

        try:
            for event in self.controller.read_loop():
                if not self.running:
                    break

                if event.type == ecodes.EV_KEY:
                    self.handle_button_press(event)

                elif event.type == ecodes.EV_ABS:
                    self.handle_axis_motion(event)

        except Exception as e:
            print(f"❌ Controller error: {e}")
            self.running = False

    def start(self):
        """Start the Guitar Hero bridge"""
        print("🚀 Starting Guitar Hero RNBO Bridge...")

        # Find controller
        if not self.find_guitar_hero_controller():
            print("💡 Make sure your Guitar Hero controller is connected via USB")
            return False

        # Start OSC server
        if not self.start_osc_server():
            return False

        # Start controller processing
        self.running = True
        controller_thread = threading.Thread(target=self.controller_worker)
        controller_thread.daemon = True
        controller_thread.start()

        print("✅ Guitar Hero RNBO Bridge started successfully!")
        print("🎸 Play your Guitar Hero controller to control RNBO parameters")
        print("📡 OSC feedback available on port", self.listen_port)

        return True

    def stop(self):
        """Stop the Guitar Hero bridge"""
        print("🛑 Stopping Guitar Hero RNBO Bridge...")
        self.running = False

        if self.server:
            self.server.shutdown()
            print("📡 OSC server stopped")

        print("✅ Bridge stopped")

def main():
    parser = argparse.ArgumentParser(description='Guitar Hero to RNBO OSC Bridge')
    parser.add_argument('--rnbo-host', default='127.0.0.1',
                       help='RNBO host IP address (default: 127.0.0.1)')
    parser.add_argument('--rnbo-port', type=int, default=8000,
                       help='RNBO OSC input port (default: 8000)')
    parser.add_argument('--listen-port', type=int, default=8001,
                       help='Bridge OSC listen port (default: 8001)')

    args = parser.parse_args()

    bridge = GuitarHeroRNBOBridge(
        rnbo_host=args.rnbo_host,
        rnbo_port=args.rnbo_port,
        listen_port=args.listen_port
    )

    def signal_handler(sig, frame):
        print("\n🛑 Received interrupt signal...")
        bridge.stop()
        sys.exit(0)

    # Set up signal handlers
    signal.signal(signal.SIGINT, signal_handler)
    signal.signal(signal.SIGTERM, signal_handler)

    # Start bridge
    if bridge.start():
        # Keep main thread alive
        try:
            while bridge.running:
                time.sleep(1)
        except KeyboardInterrupt:
            pass
        finally:
            bridge.stop()
    else:
        sys.exit(1)

if __name__ == "__main__":
    main()