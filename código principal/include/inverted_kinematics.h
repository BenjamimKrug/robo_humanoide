#ifndef INVERTED_KINEMATICS_H_
#define INVERTED_KINEMATICS_H_

#define MAX_LEG_HEIGHT 222.0f
#define ANK_TO_FT_DISTANCE 53.0f
#define KN_TO_ANK_DISTANCE 77.0f
#define TG_TO_KN_DISTANCE 89.0f

typedef struct 
{
    float position[3];
    float rotation[3];
} coordinate_data_t;

extern coordinate_data_t hip_position;

void handle_kinematics();

#endif