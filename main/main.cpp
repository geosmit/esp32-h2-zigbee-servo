#include <Arduino.h>
#include <Zigbee.h>

// Define pins
#define MOSFET_PIN 2  // Pin for MOSFET control
#define SERVO_PIN 3   // Pin for servo signal

// Zigbee variables
ZigbeeLight zbLight(1);  // Endpoint 1

// Servo control using LEDC
#define SERVO_CHANNEL 0
#define SERVO_FREQ 50  // 50 Hz for servo
#define SERVO_RESOLUTION 16  // 16-bit resolution

// Servo angles in microseconds
#define SERVO_MIN_US 500   // 0 degrees
#define SERVO_MAX_US 2500  // 180 degrees

// Callback for light state change (On/Off commands)
void lightCallback(bool state) {
    Serial.printf("Received Zigbee command: %s\n", state ? "ON" : "OFF");

    if (state) {
        // Turn on MOSFET
        digitalWrite(MOSFET_PIN, HIGH);
        delay(10);  // Wait 10ms for voltage stabilization

        // Set servo to position (90 degrees = 1500us pulse)
        uint32_t duty = (1500 * ((1 << SERVO_RESOLUTION) - 1)) / 20000;
        ledcWrite(SERVO_PIN, duty);
        delay(500);  // Wait for movement

        // Turn off MOSFET
        digitalWrite(MOSFET_PIN, LOW);
    }
}

void setup() {
    Serial.begin(115200);

    // Initialize pins
    pinMode(MOSFET_PIN, OUTPUT);
    digitalWrite(MOSFET_PIN, LOW);

    // Initialize servo PWM
    ledcAttach(SERVO_PIN, SERVO_FREQ, SERVO_RESOLUTION);

    // Set callback for light changes
    zbLight.onLightChange(lightCallback);

    // Add endpoint to Zigbee
    Zigbee.addEndpoint(&zbLight);

    // Start Zigbee as End Device
    Zigbee.begin(ZIGBEE_END_DEVICE);

    Serial.println("Zigbee Fingerbot initialized");
}

void loop() {
    // Arduino loop - can be used for other tasks
    delay(1000);
}

extern "C" void app_main() {
    initArduino();
    setup();
    while (true) {
        loop();
    }
}