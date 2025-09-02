#include <Adafruit_NeoPixel.h>

#define LED_PIN     6
#define LED_COUNT   14
#define BUTTON_PIN  2

Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

int mode = 6; // Inicia desligado
bool lastButtonState = HIGH;
bool buttonPressed = false;
unsigned long buttonPressTime = 0;

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  strip.begin();
  strip.show(); // Apaga os LEDs
}

void loop() {
  handleButton();
  runMode();
}

void handleButton() {
  bool currentState = digitalRead(BUTTON_PIN);

  // Botão pressionado
  if (currentState == LOW && lastButtonState == HIGH) {
    buttonPressTime = millis();
    buttonPressed = true;
  }

  // Botão ainda pressionado: verifica se passou de 3s
  if (currentState == LOW && buttonPressed) {
    if (millis() - buttonPressTime >= 1000) {
      mode = 6; // Desliga imediatamente
      buttonPressed = false; // Evita múltiplas execuções
    }
  }

  // Botão liberado
  if (currentState == HIGH && lastButtonState == LOW) {
    if (buttonPressed) {
      mode = (mode + 1) % 7;
      buttonPressed = false;
    }
  }

  lastButtonState = currentState;
}

void runMode() {
  switch (mode) {
    case 0: setColor(255, 147, 41); break;      // Branco quente
    case 1: setColor(255, 0, 0); break;         // Vermelho
    case 2: setColor(0, 255, 0); break;         // Verde
    case 3: setColor(0, 0, 255); break;         // Azul
    case 4: fadeEffect(); break;               // Fade
    case 5: rainbowEffect(); break;            // Arco-íris
    case 6: setColor(0, 0, 0); break;           // Desligado
  }
}

void setColor(uint8_t r, uint8_t g, uint8_t b) {
  for (int i = 0; i < strip.numPixels(); i++) {
    strip.setPixelColor(i, strip.Color(r, g, b));
  }
  strip.show();
}

void fadeEffect() {
  static uint8_t r = 255, g = 0, b = 0;
  static int phase = 0;

  switch (phase) {
    case 0: g++; if (g == 255) phase++; break;
    case 1: r--; if (r == 0) phase++; break;
    case 2: b++; if (b == 255) phase++; break;
    case 3: g--; if (g == 0) phase++; break;
    case 4: r++; if (r == 255) phase++; break;
    case 5: b--; if (b == 0) phase = 0; break;
  }

  setColor(r, g, b);
  delay(2);
}

void rainbowEffect() {
  static uint16_t j = 0;

  for (int i = 0; i < strip.numPixels(); i++) {
    uint16_t hue = (i * 65536L / strip.numPixels() + j) % 65536;
    strip.setPixelColor(i, strip.gamma32(strip.ColorHSV(hue, 255, 255)));
  }

  strip.show();
  j += 800;
  delay(15);
}
