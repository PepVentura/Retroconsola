/*
  Esplora Arcade Handheld - mando USB para Raspberry Pi Zero 2 W

  La Arduino Esplora se presenta como un gamepad USB estándar.
  No necesita librerías externas: solo "Esplora" (gestor de librerías).

    Joystick               -> ejes X/Y
    Botón abajo            -> 1
    Botón derecha          -> 2
    Botón izquierda        -> 3
    Botón arriba           -> 4
    Gatillo L  (D3)        -> 5
    Gatillo R  (D11)       -> 6
    Coin/Select (entrada A)-> 7
    Start       (entrada B)-> 8
    Pulsación del joystick -> 9
    Start + arriba/abajo   -> subir/bajar volumen

  Todos los botones añadidos cierran a GND.
  D3 y D11 usan la resistencia interna. Las entradas TinkerKit A y B
  necesitan una resistencia de 10 k entre la señal y 5 V.
*/

#include <Esplora.h>
#include <HID.h>

// false: prueba en mesa, sin Start ni Coin soldados.
//        Pulsar el joystick = Start; deslizador a la izquierda = Coin.
// true:  Start y Coin ya conectados a las entradas TinkerKit.
// No poner true sin las resistencias: las entradas al aire dan
// pulsaciones fantasma.
const bool START_COIN_INSTALLED = false;

const int DEAD_ZONE = 100;            // zona muerta del joystick (0-511)
const int VOLUME_THRESHOLD = 64;      // recorrido para cambiar volumen (0-127)
const byte DEBOUNCE_MS = 5;
const unsigned int START_HOLD_MS = 400;
const unsigned int START_PULSE_MS = 60;
const unsigned int VOLUME_REPEAT_MS = 150;

const byte PIN_L = 3;
const byte PIN_R = 11;

const byte REPORT_GAMEPAD = 3;
const byte REPORT_VOLUME = 4;

const unsigned int BTN_DOWN  = 1 << 0;
const unsigned int BTN_RIGHT = 1 << 1;
const unsigned int BTN_LEFT  = 1 << 2;
const unsigned int BTN_UP    = 1 << 3;
const unsigned int BTN_L     = 1 << 4;
const unsigned int BTN_R     = 1 << 5;
const unsigned int BTN_COIN  = 1 << 6;
const unsigned int BTN_START = 1 << 7;
const unsigned int BTN_STICK = 1 << 8;

static const uint8_t hidDescriptor[] PROGMEM = {
  // Gamepad: 10 botones y dos ejes
  0x05, 0x01,             // Usage Page (Generic Desktop)
  0x09, 0x05,             // Usage (Game Pad)
  0xA1, 0x01,             // Collection (Application)
  0x85, REPORT_GAMEPAD,   //   Report ID
  0x05, 0x09,             //   Usage Page (Button)
  0x19, 0x01,             //   Usage Minimum (1)
  0x29, 0x0A,             //   Usage Maximum (10)
  0x15, 0x00,             //   Logical Minimum (0)
  0x25, 0x01,             //   Logical Maximum (1)
  0x75, 0x01,             //   Report Size (1)
  0x95, 0x0A,             //   Report Count (10)
  0x81, 0x02,             //   Input (Data, Variable, Absolute)
  0x95, 0x06,             //   Report Count (6)
  0x81, 0x03,             //   Input (Constant): relleno
  0x05, 0x01,             //   Usage Page (Generic Desktop)
  0x09, 0x30,             //   Usage (X)
  0x09, 0x31,             //   Usage (Y)
  0x15, 0x81,             //   Logical Minimum (-127)
  0x25, 0x7F,             //   Logical Maximum (127)
  0x75, 0x08,             //   Report Size (8)
  0x95, 0x02,             //   Report Count (2)
  0x81, 0x02,             //   Input (Data, Variable, Absolute)
  0xC0,                   // End Collection

  // Teclas de volumen
  0x05, 0x0C,             // Usage Page (Consumer)
  0x09, 0x01,             // Usage (Consumer Control)
  0xA1, 0x01,             // Collection (Application)
  0x85, REPORT_VOLUME,    //   Report ID
  0x15, 0x00,             //   Logical Minimum (0)
  0x25, 0x01,             //   Logical Maximum (1)
  0x09, 0xE9,             //   Usage (Volume Increment)
  0x09, 0xEA,             //   Usage (Volume Decrement)
  0x75, 0x01,             //   Report Size (1)
  0x95, 0x02,             //   Report Count (2)
  0x81, 0x02,             //   Input (Data, Variable, Absolute)
  0x95, 0x06,             //   Report Count (6)
  0x81, 0x03,             //   Input (Constant): relleno
  0xC0                    // End Collection
};

struct GamepadReport {
  uint16_t buttons;
  int8_t x;
  int8_t y;
} __attribute__((packed));

GamepadReport lastReport = {0, 0, 0};

// Lectura con antirrebotes
unsigned int rawButtons = 0;
unsigned int stableButtons = 0;
unsigned long rawChangedAt = 0;

// Start se retiene un momento para distinguirlo de Start + volumen
enum StartState { START_IDLE, START_WAITING, START_SENT, START_PULSE, START_VOLUME };
StartState startState = START_IDLE;
unsigned long startSince = 0;
unsigned long lastVolumeAt = 0;

int8_t scaleAxis(int value) {
  int magnitude = abs(value);
  if (magnitude <= DEAD_ZONE) return 0;
  long scaled = (long)(magnitude - DEAD_ZONE) * 127 / (511 - DEAD_ZONE);
  if (scaled > 127) scaled = 127;
  return value < 0 ? -scaled : scaled;
}

unsigned int readButtons() {
  unsigned int b = 0;
  if (Esplora.readButton(SWITCH_DOWN)  == LOW) b |= BTN_DOWN;
  if (Esplora.readButton(SWITCH_RIGHT) == LOW) b |= BTN_RIGHT;
  if (Esplora.readButton(SWITCH_LEFT)  == LOW) b |= BTN_LEFT;
  if (Esplora.readButton(SWITCH_UP)    == LOW) b |= BTN_UP;
  if (digitalRead(PIN_L) == LOW) b |= BTN_L;
  if (digitalRead(PIN_R) == LOW) b |= BTN_R;

  bool stick = Esplora.readJoystickSwitch() < 512;
  if (START_COIN_INSTALLED) {
    if (stick) b |= BTN_STICK;
    if (Esplora.readTinkerkitInputA() < 512) b |= BTN_COIN;
    if (Esplora.readTinkerkitInputB() < 512) b |= BTN_START;
  } else {
    if (stick) b |= BTN_START;
    if (Esplora.readSlider() > 900) b |= BTN_COIN;
  }
  return b;
}

void sendVolume(bool up) {
  uint8_t keys = up ? 0x01 : 0x02;
  HID().SendReport(REPORT_VOLUME, &keys, 1);
  keys = 0;
  HID().SendReport(REPORT_VOLUME, &keys, 1);
}

// Devuelve si hay que enviar Start. En modo volumen anula el eje Y.
bool updateStart(bool pressed, bool coin, int8_t &y, unsigned long now) {
  bool volumeMove = abs(y) >= VOLUME_THRESHOLD;

  switch (startState) {
    case START_IDLE:
      if (pressed) {
        startSince = now;
        // Coin + Start (salir del juego) pasa sin espera
        startState = coin ? START_SENT : START_WAITING;
      }
      break;
    case START_WAITING:
      if (!pressed) {
        startSince = now;
        startState = START_PULSE;           // toque corto
      } else if (coin) {
        startState = START_SENT;
      } else if (volumeMove) {
        lastVolumeAt = now - VOLUME_REPEAT_MS;
        startState = START_VOLUME;
      } else if (now - startSince >= START_HOLD_MS) {
        startState = START_SENT;            // mantenido
      }
      break;
    case START_SENT:
      if (!pressed) startState = START_IDLE;
      break;
    case START_PULSE:
      if (now - startSince >= START_PULSE_MS) startState = START_IDLE;
      break;
    case START_VOLUME:
      if (!pressed) startState = START_IDLE;
      break;
  }

  if (startState == START_VOLUME) {
    if (volumeMove && now - lastVolumeAt >= VOLUME_REPEAT_MS) {
      lastVolumeAt = now;
      sendVolume(y < 0);                    // arriba = Y negativo
    }
    y = 0;
  }
  return startState == START_SENT || startState == START_PULSE;
}

void setup() {
  static HIDSubDescriptor node(hidDescriptor, sizeof(hidDescriptor));
  HID().AppendDescriptor(&node);
  pinMode(PIN_L, INPUT_PULLUP);
  pinMode(PIN_R, INPUT_PULLUP);
}

void loop() {
  unsigned long now = millis();

  unsigned int b = readButtons();
  if (b != rawButtons) {
    rawButtons = b;
    rawChangedAt = now;
  } else if (now - rawChangedAt >= DEBOUNCE_MS) {
    stableButtons = b;
  }

  GamepadReport report;
  // La Esplora da valores negativos a la derecha; USB los quiere positivos.
  // En vertical ambos usan negativo = arriba.
  report.x = scaleAxis(-Esplora.readJoystickX());
  int8_t y = scaleAxis(Esplora.readJoystickY());

  bool start = updateStart(stableButtons & BTN_START, stableButtons & BTN_COIN, y, now);
  report.y = y;
  report.buttons = stableButtons & ~BTN_START;
  if (start) report.buttons |= BTN_START;

  if (memcmp(&report, &lastReport, sizeof(report)) != 0) {
    // Solo se da por enviado si el USB lo acepta
    if (HID().SendReport(REPORT_GAMEPAD, &report, sizeof(report)) > 0) {
      lastReport = report;
    }
  }
  delay(1);
}
