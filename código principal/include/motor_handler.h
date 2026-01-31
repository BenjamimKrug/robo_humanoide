#ifndef MOTOR_HANDLER_H_
#define MOTOR_HANDLER_H_

#include "../include/servo_arrays.h"
#include "../include/servo_compensated_control.h"

extern servo_compensated servo_motor_handlers[16];

void motors_init();
void motors_handle();

#endif