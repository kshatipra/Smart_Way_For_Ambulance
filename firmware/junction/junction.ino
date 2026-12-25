// ESP32 at the crossing: switches 12 LEDs (red, yellow, green for four roads).
// There is no RFID reader connected. Type into the serial monitor instead:
//   AMB-001 3    the ambulance's tag was seen on road 3
//   passed       the ambulance has crossed

#include <junction.h>

const int PINS[NUMBER_OF_ROADS][3] = {
    // red, yellow, green
    {13, 14, 16},
    {17, 18, 19},
    {21, 22, 23},
    {25, 26, 27},
};

Junction junction;

void setup() {
  Serial.begin(115200);
  Serial.setTimeout(20);
  for (auto &road : PINS)
    for (int pin : road) pinMode(pin, OUTPUT);
  junction_init(&junction, millis());
}

void read_command() {
  if (!Serial.available()) return;
  String line = Serial.readStringUntil('\n');
  line.trim();

  if (line == "passed") {
    junction_ambulance_passed(&junction, millis());
    return;
  }
  int space = line.indexOf(' ');
  if (space < 0) return;
  String tag = line.substring(0, space);
  int road = line.substring(space + 1).toInt() - 1;
  if (is_ambulance_tag(tag.c_str()) && junction_ambulance_arrived(&junction, road, millis()))
    Serial.println("making way");
  else
    Serial.println("ignored");
}

void loop() {
  read_command();
  junction_update(&junction, millis());
  for (int road = 0; road < NUMBER_OF_ROADS; road++) {
    Light light = junction_light(&junction, road);
    digitalWrite(PINS[road][0], light == LIGHT_RED);
    digitalWrite(PINS[road][1], light == LIGHT_YELLOW);
    digitalWrite(PINS[road][2], light == LIGHT_GREEN);
  }
}
