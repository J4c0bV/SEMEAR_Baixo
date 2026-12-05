#ifndef ENCODER_H
#define ENCODER_H

#include "esp_err.h"
#include "driver/gpio.h"
#include "driver/pulse_cnt.h"

typedef enum {
    ENC_LEFT = 0,
    ENC_RIGHT = 1
} encoder_side_t;

// Limites do PCNT
#define PCNT_HIGH_LIMIT  10000
#define PCNT_LOW_LIMIT  -10000

// ============================================================
// Para trocar de pinos: deixe ATIVO apenas um conjunto
// (comente os outros). Nunca deixe dois conjuntos ativos.
// ============================================================

// --- Brunão ---
// Encoder esquerdo (E1/E2)
#define CHA_ENCODER_1L    GPIO_NUM_25 // E1: IO25
#define CHA_ENCODER_2L    GPIO_NUM_26 // E2: IO26

// Encoder direito (E3/E4)
//GPIO 34 e 35 são apenas entrada e NÃO têm pull-up/pull-down interno:
//se o encoder for open-collector, use pull-up externo (4,7k a 10k para 3,3V).
#define CHA_ENCODER_1R    GPIO_NUM_34 // E3: IO34
#define CHA_ENCODER_2R    GPIO_NUM_35 // E4: IO35

// --- PINOS CAIO DUARTE ---
// Encoder A (direito)
/*
#define CHA_ENCODER_1R    GPIO_NUM_22 // D22
#define CHA_ENCODER_2R    GPIO_NUM_23 // D23

// // Encoder B (esquerdo)
// // ATENÇÃO: GPIO 16 e 17 são usados pela PSRAM em módulos ESP32-WROVER.
#define CHA_ENCODER_1L    GPIO_NUM_16 // IO16
#define CHA_ENCODER_2L    GPIO_NUM_17 // IO17
*/

// --- PINOS Leitão ---
// Encoder 1 (direito)
//#define CHA_ENCODER_1R    GPIO_NUM_16 // EncoderA_1
//#define CHA_ENCODER_2R    GPIO_NUM_17 // EncoderB_1

// Encoder 2 (esquerdo)
//#define CHA_ENCODER_1L    GPIO_NUM_32 // EncoderA_2
//#define CHA_ENCODER_2L    GPIO_NUM_14 // EncoderB_2

// --- PINOS SASSI ---
// //Encoder 1 (direito)
// #define CHA_ENCODER_1R    GPIO_NUM_25 // EncoderA_1
// #define CHA_ENCODER_2R    GPIO_NUM_32 // EncoderB_1

// //Encoder 2 (esquerdo)
// #define CHA_ENCODER_1L    GPIO_NUM_26 // EncoderA_2
// #define CHA_ENCODER_2L    GPIO_NUM_33 // EncoderB_2

// --- PINOS RICARDO ---
// Encoder motor 1 (direito)
//#define CHA_ENCODER_1R    GPIO_NUM_17
//#define CHA_ENCODER_2R    GPIO_NUM_16

// Encoder motor 2 (esquerdo)
//#define CHA_ENCODER_1L    GPIO_NUM_18
//#define CHA_ENCODER_2L    GPIO_NUM_19

// --- PINOS Joe ---
// Encoder motor 1 (direito)
//#define CHA_ENCODER_1R    GPIO_NUM_12
//#define CHA_ENCODER_2R    GPIO_NUM_14

// Encoder motor 2 (esquerdo)
//#define CHA_ENCODER_1L    GPIO_NUM_26
//#define CHA_ENCODER_2L    GPIO_NUM_25

/* Macro functions: escolhem o pino conforme o lado */
#define ENCODER_INPUT_A(SIDE) (((SIDE) == ENC_RIGHT) ? CHA_ENCODER_1R : CHA_ENCODER_1L)
#define ENCODER_INPUT_B(SIDE) (((SIDE) == ENC_RIGHT) ? CHA_ENCODER_2R : CHA_ENCODER_2L)

// Unidades PCNT de cada lado (preenchidas por init_encoder)
extern pcnt_unit_handle_t selected_encoder_L;
extern pcnt_unit_handle_t selected_encoder_R;

pcnt_unit_handle_t init_encoder(encoder_side_t side);

// Pulsos desde a última chamada (sem perder pulsos entre leitura e zeragem)
int get_encoder_vel(pcnt_unit_handle_t handler);

// Contagem atual da unidade PCNT
int get_encoder_position(pcnt_unit_handle_t handler);

#endif