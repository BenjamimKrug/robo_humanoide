#ifndef PINOUT_H_
#define PINOUT_H_

#define SERVO_CONTROL_OUT 32
#define SHUTOFF_IN 34
#define I_SENS_IN 35
#define L_FT_ANGLE 39
#define R_FT_ANGLE 36

#define I2C_SDA 33
#define I2C_SCL 25

#define MAIN_TX 1
#define MAIN_RX 3

#define L_ANK_PWM GPIO_NUM_27 // Left Ankle: Tornozelo esquerdo
#define L_ELB_PWM GPIO_NUM_16 // Left Elbow: Cotovelo esquerdo
#define L_FT_PWM GPIO_NUM_26 // Left Foot: Pé esquerdo
#define L_HP_PWM GPIO_NUM_13 // Left Hip: Cintura esquerdo
#define L_KN_PWM GPIO_NUM_14 // Left Knee: Joelho esquerdo
#define L_SH_PWM GPIO_NUM_17 // Left Shoulder: Ombro esquerdo
#define L_TG_PWM GPIO_NUM_12 // Left Thigh: Coxa esquerdo
#define L_TX_PWM GPIO_NUM_5 // Left Torax motor: Motor esquerdo do torax 

#define R_ANK_PWM GPIO_NUM_22 // Right Ankle: Tornozelo direito
#define R_ELB_PWM GPIO_NUM_15 // Right Elbow: Cotovelo direito
#define R_FT_PWM GPIO_NUM_23 // Right Foot: Pé direito
#define R_HP_PWM GPIO_NUM_13 // Right Hip: Cintura direito
#define R_KN_PWM GPIO_NUM_21 // Right Knee: Joelho direito
#define R_SH_PWM GPIO_NUM_2 // Right Shoulder: Ombro direito
#define R_TG_PWM GPIO_NUM_19 // Right Thigh: Coxa direito
#define R_TX_PWM GPIO_NUM_4 // Right Torax motor: Motor direito do torax 

#endif