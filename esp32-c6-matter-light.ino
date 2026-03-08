// additional boards manager url: https://espressif.github.io/arduino-esp32/package_esp32_index.json
// esp32 version 3.3.6 is needed in boards manager - the current latest version 3.3.7 crashes

#include <Matter.h>
#include <Preferences.h>

MatterDimmableLight matterLight;

Preferences matterPref;
const char *onOffPrefKey = "OnOff";
const char *brightnessPrefKey = "Brightness";

uint32_t button_time_stamp = 0;
bool button_state = false;

bool onLightChange(bool state, uint8_t brightness) {
  Serial.printf("Light change: %d %d \n", state, brightness);
  if (state) {
    analogWrite(LED_BUILTIN, 255 - brightness);
  } else {
    analogWrite(LED_BUILTIN, 255);
  }
  matterPref.putUChar(brightnessPrefKey, brightness);
  matterPref.putBool(onOffPrefKey, state);
  return true;
}

void setup() {
  pinMode(BOOT_PIN, INPUT_PULLUP);
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);
  matterPref.begin("MatterPrefs", false);
  bool lastOnOffState = matterPref.getBool(onOffPrefKey, true);
  uint8_t lastBrightness = matterPref.getUChar(brightnessPrefKey, 15);
  matterLight.begin(lastOnOffState, lastBrightness);
  matterLight.onChange(onLightChange);
  Matter.begin();
  if (!Matter.isDeviceCommissioned()) {
    Serial.println("Device is not commissioned. Waiting for setup...");
    Serial.print("Manual pairing code: ");
    Serial.println(Matter.getManualPairingCode());
    Serial.print("QR code URL: ");
    Serial.println(Matter.getOnboardingQRCodeUrl());
  } else {
    Serial.println("Device is already commissioned.");
    matterLight.updateAccessory();
  }
}

void loop() {
  if (digitalRead(BOOT_PIN) == LOW && !button_state) {
    button_time_stamp = millis();
    button_state = true;
  }
  uint32_t time_diff = millis() - button_time_stamp;
  if (digitalRead(BOOT_PIN) == HIGH && button_state && time_diff > 250) {
    Serial.println("User button released. Toggling Light!");
    matterLight.toggle();  
    button_state = false;
  }
  if (button_state && time_diff > 5000) {
    Serial.println("Decommissioning the Light Matter Accessory. It shall be commissioned again.");
    matterLight = false;
    Matter.decommission();
    button_time_stamp = millis();
  }
}