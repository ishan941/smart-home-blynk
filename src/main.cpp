#define BLYNK_TEMPLATE_ID "TMPL6DTeDlnUm"
#define BLYNK_TEMPLATE_NAME "Smart Home"
#define BLYNK_AUTH_TOKEN "UfHWRbOLdKagIQR5rh5ekDPbBW9kvXPk"

#define BLYNK_PRINT Serial

#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

// =====================================================
// Wi-Fi credentials
// =====================================================

char ssid[] = "NTFiber-1904";
char pass[] = "KRuk3rMj";

// =====================================================
// Pin configuration
// =====================================================

// Relay controlling the 12V LED strip
#define LED_RELAY_PIN 18

// 130 motor — L298N Channel A
#define MOTOR_130_IN1 26
#define MOTOR_130_IN2 27

// N20 motor — L298N Channel B
#define MOTOR_N20_IN3 32
#define MOTOR_N20_IN4 33

// Most relay modules are active LOW
#define RELAY_ON LOW
#define RELAY_OFF HIGH

// =====================================================
// Device control functions
// =====================================================

void controlLedStrip(bool state)
{
  if (state)
  {
    digitalWrite(LED_RELAY_PIN, RELAY_ON);
    Serial.println("LED strip: ON");
  }
  else
  {
    digitalWrite(LED_RELAY_PIN, RELAY_OFF);
    Serial.println("LED strip: OFF");
  }
}

void control130Motor(bool state)
{
  if (state)
  {
    // Motor rotates in one direction
    digitalWrite(MOTOR_130_IN1, HIGH);
    digitalWrite(MOTOR_130_IN2, LOW);

    Serial.println("130 motor: ON");
  }
  else
  {
    // Motor stopped
    digitalWrite(MOTOR_130_IN1, LOW);
    digitalWrite(MOTOR_130_IN2, LOW);

    Serial.println("130 motor: OFF");
  }
}

void controlN20Motor(bool state)
{
  if (state)
  {
    // Motor rotates in one direction
    digitalWrite(MOTOR_N20_IN3, HIGH);
    digitalWrite(MOTOR_N20_IN4, LOW);

    Serial.println("N20 motor: ON");
  }
  else
  {
    // Motor stopped
    digitalWrite(MOTOR_N20_IN3, LOW);
    digitalWrite(MOTOR_N20_IN4, LOW);

    Serial.println("N20 motor: OFF");
  }
}

// =====================================================
// Blynk controls
// =====================================================

// V0 controls the LED strip
BLYNK_WRITE(V0)
{
  bool state = param.asInt();
  controlLedStrip(state);
}

// V1 controls the 130 motor
BLYNK_WRITE(V1)
{
  bool state = param.asInt();
  control130Motor(state);
}

// V2 controls the N20 motor
BLYNK_WRITE(V2)
{
  bool state = param.asInt();
  controlN20Motor(state);
}

// Called whenever ESP32 connects to Blynk
BLYNK_CONNECTED()
{
  Serial.println("Connected to Blynk Cloud!");

  /*
     For safety, motors are forced OFF whenever the ESP32
     restarts or reconnects.
  */

  control130Motor(false);
  controlN20Motor(false);

  Blynk.virtualWrite(V1, 0);
  Blynk.virtualWrite(V2, 0);

  /*
     Restore the LED strip's previous Blynk switch state.
  */

  Blynk.syncVirtual(V0);
}

// =====================================================
// Setup
// =====================================================

void setup()
{
  Serial.begin(115200);

  Serial.println();
  Serial.println("ESP32 Smart Home Controller Starting...");

  // Configure pins
  pinMode(LED_RELAY_PIN, OUTPUT);

  pinMode(MOTOR_130_IN1, OUTPUT);
  pinMode(MOTOR_130_IN2, OUTPUT);

  pinMode(MOTOR_N20_IN3, OUTPUT);
  pinMode(MOTOR_N20_IN4, OUTPUT);

  // Keep everything OFF during startup
  controlLedStrip(false);
  control130Motor(false);
  controlN20Motor(false);

  Serial.println("Connecting to Wi-Fi and Blynk...");

  Blynk.begin(
      BLYNK_AUTH_TOKEN,
      ssid,
      pass);
}

// =====================================================
// Main loop
// =====================================================

void loop()
{
  Blynk.run();
}