# TheCoolGuitar
The cool guitar im building [:

This a dual-mode electric guitar featuring a physical switch to toggle between traditional analog 1/4" jack output and onboard USB MIDI conversion, allowing it to function either as a standard electric guitar or a native MIDI controller without external gear.

## How It Works

1. **Dual-Mode Hardware & Signal Conditioning (`ElectricGuitarDesigns/`)**
   - **Output Mode Switch:** Routes the pickup signal either directly to a standard 1/4" output jack for traditional amp/interface use, or into the onboard microcontroller circuit for MIDI mode.
   - **Signal Conditioning:** In MIDI mode, the raw AC pickup signal is DC-biased to 2.5V using a voltage divider so it can be safely read by the microcontroller's analog input (`A0`).
   - Includes a custom KiCad schematic, PCB layout, and symbol library (`GuitarExt.kicad_sym`) for the onboard electronics.

2. **Real-Time Pitch & Velocity Detection (`ElectricGuitarCode/ElectricGuitarCode.ino`)**
   - **High-Speed Sampling:** Adjusts the microcontroller's ADC prescaler (to 16, ~77 kHz sample rate) to accurately capture guitar frequencies across 25 ms sampling windows.
   - **Zero-Crossing Pitch Tracking:** Measures rising-edge crossings past the 2.5V midpoint (with hysteresis to reject noise) to calculate the fundamental frequency in Hz, filtering within standard guitar range (`70 Hz – 1200 Hz`).
   - **Dynamic Velocity & Note Tracking:** Converts detected frequencies into standard MIDI note numbers and maps peak-to-peak signal amplitude to MIDI velocity (`40–127`), automatically handling note-on, pitch changes/slides, and note-off decay thresholds.
   - **USB MIDI Output:** Sends standard `Note On` and `Note Off` packets directly over USB via `MIDIUSB`.

3. **Hardware & Sourcing (`PriceSheet.xlsx`)**
   - Full parts list and cost breakdown for the guitar hardware, switch, and electronic components.
