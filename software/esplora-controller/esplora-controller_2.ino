/*
  Esplora Arcade Handheld - mando USB para Raspberry Pi Zero 2 W

  La Arduino Esplora se presenta como teclado USB:
    Joystick          -> flechas del cursor
    Botones 1 a 4     -> A, B, X, Y
    Pulsación del joystick-> 5 (coin)

  Pendiente: gatillos L/R por entradas TinkerKit y volumen
  con el deslizador inferior.
*/

#include <Esplora.h>
#include <Keyboard.h>

const int DEAD_ZONE = 180;

bool lastUp = false;
bool lastDown = false;
bool lastLeft = false;
bool lastRight = false;
bool lastButtons[4] = {false, false, false, false};
bool lastJoystickButton = false;

const char buttonKeys[4] = {'a', 'b', 'x', 'y'};
const int buttonPins[4] = {SWITCH_1, SWITCH_2, SWITCH_3, SWITCH_4};

void setKey(bool pressed, bool &last, char key) {
  if (pressed && !last) {
    Keyboard.press(key);
  } else if (!pressed && last) {
    Keyboard.release(key);
  }
  last = pressed;
}

void setup() {
  Keyboard.begin();
}

void loop() {
  int x = Esplora.readJoystickX();
  int y = Esplora.readJoystickY();

  setKey(y > DEAD_ZONE, lastUp, KEY_UP_ARROW);
  setKey(y < -DEAD_ZONE, lastDown, KEY_DOWN_ARROW);
  setKey(x < -DEAD_ZONE, lastLeft, KEY_LEFT_ARROW);
  setKey(x > DEAD_ZONE, lastRight, KEY_RIGHT_ARROW);

  for (int i = 0; i < 4; i++) {
    bool pressed = (Esplora.readButton(buttonPins[i]) == LOW);
    setKey(pressed, lastButtons[i], buttonKeys[i]);
  }

  bool joystickPressed = (Esplora.readJoystickButton() == LOW);
  setKey(joystickPressed, lastJoystickButton, '5');

  delay(5);
}
