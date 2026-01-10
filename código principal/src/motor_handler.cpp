#include "../include/main.h"

servo_compensated servo_motor_handlers[16];

pwm_val_t calc_duty(servo_compensated *servo_)
{
    float angle = servo_->get_cur_angle();
    pwm_val_t duty = servo_->comp_array[static_cast<uint8_t>(angle)] + duty;
    Serial.printf("%u: %i, %f\n", servo_->pwm_pin, duty, angle);
    return duty;
}

void motors_init()
{
    servo_motor_handlers[0].begin(M0_comp_array, calc_duty, R_HP_PWM);
    servo_motor_handlers[1].begin(M1_comp_array, calc_duty, L_HP_PWM);
    servo_motor_handlers[2].begin(M2_comp_array, calc_duty, R_TG_PWM);
    servo_motor_handlers[3].begin(M3_comp_array, calc_duty, L_TG_PWM);
    servo_motor_handlers[4].begin(M4_comp_array, calc_duty, R_KN_PWM);
    servo_motor_handlers[5].begin(M5_comp_array, calc_duty, L_KN_PWM);
    servo_motor_handlers[6].begin(M6_comp_array, calc_duty, R_ANK_PWM);
    servo_motor_handlers[7].begin(M7_comp_array, calc_duty, L_ANK_PWM);
    servo_motor_handlers[8].begin(M8_comp_array, calc_duty, R_FT_PWM);
    servo_motor_handlers[9].begin(M9_comp_array, calc_duty, L_FT_PWM);
    // servo_motor_handlers[10].begin(M10_comp_array, calc_duty, R_TX_PWM);
    // servo_motor_handlers[11].begin(M11_comp_array, calc_duty, L_TX_PWM);
    // servo_motor_handlers[12].begin(M12_comp_array, calc_duty, R_SH_PWM);
    // servo_motor_handlers[13].begin(M13_comp_array, calc_duty, L_SH_PWM);
    // servo_motor_handlers[14].begin(M14_comp_array, calc_duty, R_ELB_PWM);
    // servo_motor_handlers[15].begin(M15_comp_array, calc_duty, L_ELB_PWM);
}

void motors_handle()
{
    for (uint8_t i = 0; i < 16; i++)
    {
        servo_motor_handlers[i].handle();
    }
}