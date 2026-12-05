#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_err.h"
#include "esp_log.h"
#include "motor.h"
#include "encoder.h"
#include "uart.h"

static const char *TAG = "MAIN";

// Instancia a variável global declarada como 'extern' no uart.h
data_t G_CMD = {0};

void app_main(void)
{
    //init_gpio();
    //init_pwm();

    //pcnt_unit_handle_t encoder_left  = init_encoder(ENC_LEFT);
    //pcnt_unit_handle_t encoder_right = init_encoder(ENC_RIGHT);

    ESP_LOGI(TAG,"OIIIIIIIIIII");
    // Inicializa o driver e o protocolo definidos em uart.c
     ESP_ERROR_CHECK(uart_init());
     ESP_LOGI(TAG, "UART inicializada. Aguardando dados do alto nível...");

    // update_motor(LEFT,400);
    // update_motor(RIGHT,400);

     float last_left = 0.0f;
     float last_right = 0.0f;

    while (1) {
        // Lê os bytes disponíveis e atualiza G_CMD quando um frame válido chega
        // (já possui timeout interno de 20 ms, dispensando o vTaskDelay de 1000 ms)
        uart_read();
        
         // Se novos dados válidos foram recebidos, processa e envia de volta
            if (G_CMD.left_data != last_left || G_CMD.right_data != last_right) {
                last_left = G_CMD.left_data;
                last_right = G_CMD.right_data;
                ESP_LOGI(TAG, "Valor target esquerdo: %.2f, valor target direito: %.2f", G_CMD.left_data, G_CMD.right_data);
            // //     // --- Aqui você pode acionar os motores ou ler os encoders ---
            update_motor(LEFT, (int)G_CMD.left_data);
            update_motor(RIGHT, (int)G_CMD.right_data);
            //     // ------------------------------------------------------------
            //update_motor(LEFT,400);
            //update_motor(RIGHT,400);
            // Envia os dados de volta para o alto nível no formato do protocolo
            uart_send(G_CMD.left_data, G_CMD.right_data);
        }

        vTaskDelay(pdMS_TO_TICKS(1000));
        //int left_tick  = get_encoder_position(encoder_left);
        //int right_tick = get_encoder_position(encoder_right);

        //ESP_LOGI(TAG, "Direito: %d, Esquerdo: %d", left_tick,right_tick);

        //ESP_LOGI(TAG,"OIIIIIIIIIII");
        //}
    }
}