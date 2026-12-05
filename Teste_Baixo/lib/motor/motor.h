#ifndef MOTOR_H
#define MOTOR_H

#include "esp_err.h"
#include "driver/gpio.h"
#include "driver/ledc.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <stdlib.h>

typedef enum { // agrupa os motores
    LEFT,
    RIGHT
} motor_side_t;

#define LOW  0
#define HIGH 1

// ============================================================
// Para trocar de pinos: deixe ATIVO apenas um conjunto
// (comente os outros). Nunca deixe dois conjuntos ativos.
// ============================================================

// --- Brunão ---
// STBY não foi informado nesta lista: mantido em IO33.
// Se o STBY da sua ponte H estiver ligado direto em 3,3V, pode ignorar.
#define STBY_PIN GPIO_NUM_33 // STBY: IO33

// Motor A (Esquerdo)
#define INPUT_LEFT_1      GPIO_NUM_18 // A1: IO18
#define INPUT_LEFT_2      GPIO_NUM_17 // A2: IO17
#define LEDC_OUTPUT_LEFT  GPIO_NUM_16 // PWMA: IO16 (pino que controla a velocidade)

// Motor B (Direito)
#define INPUT_RIGHT_1     GPIO_NUM_19 // B1: IO19
#define INPUT_RIGHT_2     GPIO_NUM_21 // B2: IO21
#define LEDC_OUTPUT_RIGHT GPIO_NUM_22 // PWMB: IO22

// --- PINOS CAIO DUARTE ---

/*
#define STBY_PIN GPIO_NUM_33 // STBY: IO33

// Motor A (Esquerdo)
#define INPUT_LEFT_1      GPIO_NUM_32 // AIN1: IO32
#define INPUT_LEFT_2      GPIO_NUM_26 // AIN2: IO26
#define LEDC_OUTPUT_LEFT  GPIO_NUM_27 // PWMA: IO27

// Motor B (Direito)
#define INPUT_RIGHT_1     GPIO_NUM_25 // BIN1: IO25
#define INPUT_RIGHT_2     GPIO_NUM_14 // BIN2: IO14
#define LEDC_OUTPUT_RIGHT GPIO_NUM_13 // PWMB: IO13

*/
// --- PINOS SASSI ---
// #define STBY_PIN GPIO_NUM_19 // Stby=19

// //Motor 1 / A (Esquerdo)
// #define INPUT_LEFT_1      GPIO_NUM_18 // InputA_1=18
// #define INPUT_LEFT_2      GPIO_NUM_4  // InputA_2=4
// #define LEDC_OUTPUT_LEFT  GPIO_NUM_14 // pwm_1=14

// //Motor 2 / B (Direito)
// #define INPUT_RIGHT_1     GPIO_NUM_22 // InputB_1=22
// #define INPUT_RIGHT_2     GPIO_NUM_21 // InputB_2=21
// #define LEDC_OUTPUT_RIGHT GPIO_NUM_23 // pwm_2=23

// --- PINOS Leitão ---
// #define STBY_PIN //Sem STBY

// // Motor 1 / A 
// #define INPUT_LEFT_1      GPIO_NUM_19 // InputA_1=18
// #define INPUT_LEFT_2      GPIO_NUM_18  // InputA_2=17
// #define LEDC_OUTPUT_LEFT  GPIO_NUM_4 // pwm_1=16

// // Motor 2 / B (Direito)
// #define INPUT_RIGHT_1     GPIO_NUM_25 // InputB_1=19
// #define INPUT_RIGHT_2     GPIO_NUM_26 // InputB_2=21
// #define LEDC_OUTPUT_RIGHT GPIO_NUM_33 // pwm_2=23

// --- PINOS JOE ---
//#define STBY_PIN GPIO_NUM_13 // Stby=??

// Motor 1 / A (Esquerdo)
//#define INPUT_LEFT_1      GPIO_NUM_18 // InputA_1=18
//#define INPUT_LEFT_2      GPIO_NUM_17  // InputA_2=17
//#define LEDC_OUTPUT_LEFT  GPIO_NUM_16 // pwm_1=16

// Motor 2 / B (Direito)
//#define INPUT_RIGHT_1     GPIO_NUM_19 // InputB_1=19
//#define INPUT_RIGHT_2     GPIO_NUM_21 // InputB_2=21
//#define LEDC_OUTPUT_RIGHT GPIO_NUM_23 // pwm_2=23

// --- PINOS RICARDO ---
//Não tem stby_PIN
//#define STBY_PIN GPIO_NUM_25 // Stby=??
// Motor esquerdo
//#define INPUT_LEFT_1      GPIO_NUM_32
//#define INPUT_LEFT_2      GPIO_NUM_33
//#define LEDC_OUTPUT_LEFT  GPIO_NUM_23

// Motor direito
//#define INPUT_RIGHT_1     GPIO_NUM_27
//#define INPUT_RIGHT_2     GPIO_NUM_14
//#define LEDC_OUTPUT_RIGHT GPIO_NUM_13

// Canais PWM para cada motor
#define LEDC_CHANNEL_LEFT   LEDC_CHANNEL_0
#define LEDC_CHANNEL_RIGHT  LEDC_CHANNEL_1

// Configuração do timer PWM
#define LEDC_MODE       LEDC_LOW_SPEED_MODE
#define LEDC_TIMER      LEDC_TIMER_0
#define LEDC_DUTY_RES   LEDC_TIMER_10_BIT   // 0–1023
#define LEDC_FREQUENCY  5000                // Hz

#define MOTOR_MAX_DUTY  1023

/* Macro functions (com parênteses para evitar problemas de precedência) */
#define MOTOR_INPUT_1(MOTOR) (((MOTOR) == LEFT) ? INPUT_LEFT_1 : INPUT_RIGHT_1)
#define MOTOR_INPUT_2(MOTOR) (((MOTOR) == LEFT) ? INPUT_LEFT_2 : INPUT_RIGHT_2)
#define MOTOR_CHANNEL(MOTOR) (((MOTOR) == LEFT) ? LEDC_CHANNEL_LEFT : LEDC_CHANNEL_RIGHT)

/* Functions */
void init_gpio(void);
void init_pwm(void);

// u: -1023 a 1023 (sinal = sentido, módulo = intensidade). u == 0 aplica freio.
esp_err_t update_motor(motor_side_t motor, int u);

#endif