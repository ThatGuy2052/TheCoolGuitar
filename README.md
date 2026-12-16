# TheCoolGuitar
The cool guitar im building [:

This a custom electric guitar with onboard analog-to-MIDI conversion, allowing the guitar to act directly as a native USB MIDI controller without external pitch-to-MIDI pedals or audio interfaces.

## How It Works

1. **Signal Conditioning (`ElectricGuitarDesigns/`)**
   - The raw AC audio signal from the guitar pickups is DC-biased to 2.5V using a voltage divider so it can be safely read by a microcontroller's analog input (`A0`).
   - Includes a custom KiCad schematic, PCB layout, and symbol library (`GuitarExt.kicad_sym`) for the onboard electronics.

2. **Real-Time Pitch & Velocity Detection (`ElectricGuitarCode/ElectricGuitarCode.ino`)**
   - **High-Speed Sampling:** Adjusts the microcontroller's ADC prescaler (to 16, ~77 kHz sample rate) to accurately capture guitar frequencies across 25 ms sampling windows.
   - **Zero-Crossing Pitch Tracking:** Measures rising-edge crossings past the 2.5V midpoint (with hysteresis to reject noise) to calculate the fundamental frequency in Hz, filtering within standard guitar range (`70 Hz – 1200 Hz`).
   - **Dynamic Velocity & Note Tracking:** Converts detected frequencies into MIDI note numbers ($69 + 12 \cdot \log_2(f / 440)$) and maps peak-to-peak signal amplitude to MIDI velocity (`40–127`), automatically handling note-on, pitch changes/slides, and note-off decay thresholds.
   - **USB MIDI Output:** Sends standard `Note On` and `Note Off` packets directly over USB via `MIDIUSB`.

3. **Hardware & Sourcing (`PriceSheet.xlsx`)**
   - Full parts list and cost breakdown for the guitar hardware and electronic components.
