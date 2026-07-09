#define GAS_SENSOR_PIN A1
#define BUZZER_PIN 3
#define THRESHOLD 53

void setup() {
    pinMode(GAS_SENSOR_PIN, INPUT);
    pinMode(BUZZER_PIN, OUTPUT);
    Serial.begin(9600);
}

void loop() {
    int gasValue = analogRead(GAS_SENSOR_PIN);
    Serial.print("Gas Sensor Value: ");
    Serial.println(gasValue);

    if (gasValue > THRESHOLD) {
        digitalWrite(BUZZER_PIN, HIGH);
        Serial.println("Smoke Detected! Buzzer ON");
    } else {
        digitalWrite(BUZZER_PIN, LOW);
    }

    delay(300);
}