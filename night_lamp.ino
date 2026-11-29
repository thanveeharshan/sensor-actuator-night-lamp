// Night lamp: reads a light sensor (LDR module) every 500 ms
// and switches an LED on when the room gets dark.

const int SENSOR_PIN = A0;                   // LDR module analog output
const int LED_PIN = 8;                       // LED (through 220 ohm resistor)
const unsigned long READ_INTERVAL_MS = 500;  // how often the sensor is read

// Two thresholds (hysteresis) so the LED doesn't flicker near the boundary.
const int DARK_BELOW = 400;    // LED turns ON below this reading
const int BRIGHT_ABOVE = 500;  // LED turns OFF above this reading

bool ledOn = false;
unsigned long lastRead = 0;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  unsigned long now = millis();
  if (now - lastRead >= READ_INTERVAL_MS) {
    lastRead = now;

    int light = analogRead(SENSOR_PIN);  // 0 - 1023

    if (!ledOn && light < DARK_BELOW) {
      ledOn = true;
    } else if (ledOn && light > BRIGHT_ABOVE) {
      ledOn = false;
    }
    digitalWrite(LED_PIN, ledOn ? HIGH : LOW);

    Serial.print("Light: ");
    Serial.print(light);
    Serial.print("  LED: ");
    Serial.println(ledOn ? "ON" : "OFF");
  }
}
