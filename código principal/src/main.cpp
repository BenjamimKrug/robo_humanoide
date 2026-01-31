#include "../include/main.h"

void setup() {
  Serial.begin(112500);
  pinMode(SERVO_CONTROL_OUT, OUTPUT);
  digitalWrite(SERVO_CONTROL_OUT, LOW);

  motors_init();
}

void loop() {
  if (Serial.available()) {
    char recebido[40];
    uint8_t i = 0;
    for (; i < sizeof(recebido) && Serial.available(); i++)
      recebido[i] = Serial.read();

    switch (recebido[0]) {
      case 'l':
        digitalWrite(SERVO_CONTROL_OUT, HIGH);
        Serial.println("ligou");
        return;

      case 'd':
        digitalWrite(SERVO_CONTROL_OUT, LOW);
        Serial.println("desligou");
        return;

      case 'a':
      {
        hip_position.position[2] = atof(&recebido[1]);
        handle_kinematics();
        break;
      }
      default:
        break;
    }
  }
  motors_handle();
}