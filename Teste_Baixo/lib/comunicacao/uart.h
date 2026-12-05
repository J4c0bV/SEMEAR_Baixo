#ifndef UART_H
#define UART_H

#include <stdint.h>
#include <string.h>
#include "esp_err.h"
#include "esp_log.h"

#ifdef __cplusplus
extern "C" {
#endif

// Estrutura dos dados trafegados no payload
// O atributo packed garante que o compilador não insira bytes extras (padding) na memória
typedef struct __attribute__((packed)) {
    float left_data;
    float right_data;
    int32_t ticks_left;
    int32_t ticks_right;
} data_t;

// Variável global que armazena o último comando válido recebido
// (Deve ser instanciada em algum arquivo .c, ex: data_t G_CMD = {0};)
extern data_t G_CMD;

// Protótipos das funções públicas
esp_err_t uart_init(void);
esp_err_t uart_send_frame(data_t *cmd);
void uart_read(void);
void uart_send(float left_data, float right_data);

#ifdef __cplusplus
}
#endif

#endif // UART_COMMUNICATION_H