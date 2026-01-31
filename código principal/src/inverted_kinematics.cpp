#include "../include/main.h"

coordinate_data_t hip_position = {
    .position = {0, 0, 0},
    .rotation = {0, 0, 0},
};

inline float to_degrees(float radians) {
    return radians * (180.0 / M_PI);
}

void handle_kinematics()
{
    if (hip_position.position[2] > MAX_LEG_HEIGHT)
        return;
    float leg_height = hip_position.position[2] - ANK_TO_FT_DISTANCE;

    constexpr float knee_angle_fixed_squares = (KN_TO_ANK_DISTANCE * KN_TO_ANK_DISTANCE) + (TG_TO_KN_DISTANCE * TG_TO_KN_DISTANCE);
    float cosine_value = (knee_angle_fixed_squares - (leg_height * leg_height)) / (2 * KN_TO_ANK_DISTANCE * TG_TO_KN_DISTANCE);
    float knee_angle =  to_degrees(acos(cosine_value));

    servo_motor_handlers[L_KN_MOTOR].set_target_angle(knee_angle - 90);
    Serial.printf("KN: %f, %f, %f, %f, %f\n",
                  servo_motor_handlers[L_KN_MOTOR].get_target_angle(),
                  knee_angle,
                  leg_height,
                  knee_angle_fixed_squares,
                  cosine_value);

    constexpr float ankle_angle_fixed_squares = (KN_TO_ANK_DISTANCE * KN_TO_ANK_DISTANCE) - (TG_TO_KN_DISTANCE * TG_TO_KN_DISTANCE);
    cosine_value = (ankle_angle_fixed_squares + (leg_height * leg_height)) / (2 * KN_TO_ANK_DISTANCE * leg_height);
    float ankle_angle = to_degrees(acos(cosine_value));

    servo_motor_handlers[L_ANK_MOTOR].set_target_angle(90.0f - ankle_angle);
    Serial.printf("ANK: %f, %f, %f, %f, %f\n",
                  servo_motor_handlers[L_ANK_MOTOR].get_target_angle(),
                  ankle_angle,
                  leg_height,
                  ankle_angle_fixed_squares,
                  cosine_value);
    Serial.print("\n");
}