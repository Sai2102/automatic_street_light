
 //Automatic Street Light System with Battery Management
 

// ---------------- PIN DEFINITIONS ----------------
#define LDR_PIN        A0
#define BATTERY_PIN    A1

#define LIGHT_RELAY    8
#define CHARGE_RELAY   9
#define GRID_RELAY     10

// ---------------- THRESHOLDS ----------------
#define LDR_DAY_THRESHOLD   600     // Adjust after calibration
#define BATTERY_MIN_VOLT   10.5
#define BATTERY_MAX_VOLT   12.6

// ---------------- FUNCTION PROTOTYPE ----------------
float mapFloat(float x, float in_min, float in_max, float out_min, float out_max);

void setup() {
  pinMode(LIGHT_RELAY, OUTPUT);
  pinMode(CHARGE_RELAY, OUTPUT);
  pinMode(GRID_RELAY, OUTPUT);

  Serial.begin(9600);
  Serial.println("Automatic Street Light System Started...");
}

void loop() {

  // -------- READ SENSORS --------
  int ldrValue = analogRead(LDR_PIN);
  int batteryADC = analogRead(BATTERY_PIN);

  // Convert ADC to battery voltage (Voltage divider ratio = 3)
  float batteryVoltage = batteryADC * (5.0 / 1023.0) * 3.0;

  // Calculate battery percentage
  float batteryPercent = mapFloat(
    batteryVoltage,
    BATTERY_MIN_VOLT,
    BATTERY_MAX_VOLT,
    0,
    100
  );

  batteryPercent = constrain(batteryPercent, 0, 100);

  // -------- STREET LIGHT CONTROL --------
  if (ldrValue < LDR_DAY_THRESHOLD) {
    digitalWrite(LIGHT_RELAY, HIGH);   // Night ON
  } else {
    digitalWrite(LIGHT_RELAY, LOW);    // Day OFF
  }

  // -------- BATTERY ENERGY MANAGEMENT --------
  if (batteryPercent < 50) {
    // Battery Low → Charge
    digitalWrite(CHARGE_RELAY, HIGH);
    digitalWrite(GRID_RELAY, LOW);
  }
  else if (batteryPercent > 80) {
    // Battery High → Send to Grid
    digitalWrite(CHARGE_RELAY, LOW);
    digitalWrite(GRID_RELAY, HIGH);
  }
  else {
    // Normal Range
    digitalWrite(CHARGE_RELAY, HIGH);
    digitalWrite(GRID_RELAY, LOW);
  }

  // -------- SERIAL DEBUG --------
  Serial.print("LDR: ");
  Serial.print(ldrValue);

  Serial.print(" | Battery: ");
  Serial.print(batteryVoltage);
  Serial.print(" V ");

  Serial.print("(");
  Serial.print(batteryPercent);
  Serial.println(" %)");

  delay(1000);
}

// ---------------- FLOAT MAP FUNCTION ----------------
float mapFloat(float x, float in_min, float in_max, float out_min, float out_max) {
  return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}
