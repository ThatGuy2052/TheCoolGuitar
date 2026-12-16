#include <MIDIUSB.h>

// Hardware & Signal Constants
const int AUDIO_PIN = A0;
const int MIDPOINT = 512;          // 2.5V DC bias from R1/R2 divider
const int THRESHOLD_ON = 45;       // Amplitude threshold to trigger a note (adjust for pickup output)
const int THRESHOLD_OFF = 25;      // Lower threshold to stop the note (hysteresis)
const byte MIDI_CHANNEL = 0;       // MIDI Channel 1 (0-15)

// State variables
int currentNote = -1;
bool noteIsPlaying = false;

void setup() {
  pinMode(AUDIO_PIN, INPUT);
  // Speed up ADC clock for faster audio sampling (prescaler 16 -> ~77kHz sample rate)
  ADCSRA = (ADCSRA & 0xf8) | 0x04;
}

void loop() {
  // Sample window (~25 milliseconds to capture low guitar frequencies like Low E at 82.4 Hz)
  unsigned long windowStart = micros();
  const unsigned long WINDOW_MICROS = 25000; 

  int minVal = 1023;
  int maxVal = 0;
  int zeroCrossings = 0;
  unsigned long firstCrossingTime = 0;
  unsigned long lastCrossingTime = 0;
  
  bool wasAbove = (analogRead(AUDIO_PIN) >= MIDPOINT);

  while (micros() - windowStart < WINDOW_MICROS) {
    int val = analogRead(AUDIO_PIN);
    
    // Track peak-to-peak amplitude
    if (val < minVal) minVal = val;
    if (val > maxVal) maxVal = val;

    // Detect rising-edge crossings past the midpoint (with small hysteresis to avoid noise)
    if (!wasAbove && val > (MIDPOINT + 10)) {
      wasAbove = true;
      unsigned long now = micros();
      if (zeroCrossings == 0) {
        firstCrossingTime = now;
      }
      lastCrossingTime = now;
      zeroCrossings++;
    } else if (wasAbove && val < (MIDPOINT - 10)) {
      wasAbove = false;
    }
  }

  int amplitude = (maxVal - minVal) / 2;

  // Check if signal is loud enough to trigger/sustain a note
  if (amplitude >= THRESHOLD_ON && zeroCrossings > 2) {
    // Calculate frequency in Hz: (cycles) / (elapsed time in seconds)
    float elapsedSeconds = (lastCrossingTime - firstCrossingTime) / 1000000.0;
    float frequency = (zeroCrossings - 1) / elapsedSeconds;

    // Filter out unrealistic frequencies for a standard guitar (70 Hz to 1200 Hz)
    if (frequency >= 70.0 && frequency <= 1200.0) {
      // Convert Hz to MIDI note number: 69 + 12 * log2(f / 440)
      int detectedNote = round(69.0 + 12.0 * (log(frequency / 440.0) / log(2.0)));
      
      // Map amplitude to MIDI velocity (40 to 127)
      byte velocity = constrain(map(amplitude, THRESHOLD_ON, 400, 40, 127), 40, 127);

      if (!noteIsPlaying) {
        noteOn(MIDI_CHANNEL, detectedNote, velocity);
        currentNote = detectedNote;
        noteIsPlaying = true;
      } 
      else if (detectedNote != currentNote) {
        // Pitch changed (e.g., slide or new string plucked)
        noteOff(MIDI_CHANNEL, currentNote, 0);
        noteOn(MIDI_CHANNEL, detectedNote, velocity);
        currentNote = detectedNote;
      }
    }
  } 
  // Turn off note when signal decays below THRESHOLD_OFF
  else if (noteIsPlaying && amplitude < THRESHOLD_OFF) {
    noteOff(MIDI_CHANNEL, currentNote, 0);
    noteIsPlaying = false;
    currentNote = -1;
  }
}

// --- MIDIUSB Helper Functions ---

void noteOn(byte channel, byte pitch, byte velocity) {
  midiEventPacket_t noteOn = {0x09, 0x90 | channel, pitch, velocity};
  MidiUSB.sendMIDI(noteOn);
  MidiUSB.flush();
}

void noteOff(byte channel, byte pitch, byte velocity) {
  midiEventPacket_t noteOff = {0x08, 0x80 | channel, pitch, velocity};
  MidiUSB.sendMIDI(noteOff);
  MidiUSB.flush();
}