#include <Arduino.h>
#include <Encoder.h>
#include <HID-Project.h>
#include <HID-Settings.h>

// Rotary encoder pins
#define PIN_CLK 2
#define PIN_DT 3
#define PIN_SW 4

Encoder volumeEncoder(PIN_CLK, PIN_DT);

long oldPosition = -999;

void setup()
{
  pinMode(PIN_SW, INPUT_PULLUP);

  // Start HID media control
  Consumer.begin();

  // Optional serial debug
  Serial.begin(115200);
}

void loop()
{
  long newPosition = volumeEncoder.read() / 2;

  // Volume up/down
  if (newPosition != oldPosition)
  {

    if (newPosition > oldPosition)
    {
      Consumer.write(MEDIA_VOLUME_DOWN);
      // Keyboard.write(KEY_RIGHT_ARROW);
      Serial.println("Volume Down");
    }
    else
    {
      Consumer.write(MEDIA_VOLUME_UP);
      // Keyboard.write(KEY_LEFT_ARROW);
      Serial.println("Volume Up");
    }

    oldPosition = newPosition;

    delay(2);
  }

  // Button press = mute
  static bool lastButtonState = HIGH;
  bool buttonState = digitalRead(PIN_SW);

  if (lastButtonState == HIGH && buttonState == LOW)
  {
    Consumer.write(MEDIA_VOLUME_MUTE);
    Serial.println("Mute");

    delay(200); // debounce
  }

  lastButtonState = buttonState;
}