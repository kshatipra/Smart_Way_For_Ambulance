# Smart Way for Ambulance

Green corridor for ambulance and patient monitoring system.

This was my bachelor's project (B.E. Electronics and Communication, 2021). An ambulance gets a green light when it comes near a crossing, and on the way the hospital can already see the patient's heart rate, oxygen and temperature.

**The code here is a rebuild from 2026.** The original code is not in this repository. I have no hardware for it now, so the sensors and the RFID tag are simulated.

```
ambulance:  sensors --> ESP32 --> WiFi --> ThingSpeak (hospital)
crossing:   RFID tag seen --> ESP32 --> traffic lights
```

## Try it

You need a C compiler and `make`, no hardware.

```
make run
make test
```

```
 24.0 s  lights  R G R R
 30.0 s  AMB-001 is coming on road 3
 30.0 s  lights  R Y R R
 33.0 s  lights  R R R R
 34.0 s  lights  R R G R
 42.0 s  AMB-001 has crossed
```

## How it works

**Crossing** (`src/junction.c`): four roads take turns. When the tag of an ambulance is seen, the open road still gets its yellow and then all roads are red for one second. Only then does the ambulance get green. Switching directly would be faster but dangerous. The ambulance keeps its green until it has crossed, or for 60 seconds at most in case that signal gets lost.

**Patient** (`src/patient.c`): checks the three values and builds the ThingSpeak message. One is sent every 15 seconds, because that is the limit of the free ThingSpeak plan. A heart rate of 0 is reported as a sensor error, since a loose sensor is more likely.

The two programs in `firmware/` use the same code on an ESP32. `ambulance` needs your WiFi and ThingSpeak key: copy `secrets.example.h` to `secrets.h`. For `junction` you type the tag into the serial monitor, for example `AMB-001 3`.

## Limits

- The ESP32 programs are only compiled, not tested on a board.
- Common RFID cards are read from a few centimetres away. A real crossing needs long-range readers.
- A second ambulance has to wait until the first one has crossed.
- The limits for "critical" are simple examples, not medical advice.
