#include "tasks.h"

#define COMM_TAG "UART_TASK"
#define CMD_TAG  "CMD_TASK"

#define SILENCE_LOG 1

data_t G_CMD = {0};

static SemaphoreHandle_t s_rcmd_mutex = NULL;
static SemaphoreHandle_t s_scmd_mutex = NULL;

static data_t s_rcmd = {0};
static data_t s_scmd = {0};

void uart_task(void *pvParameters) {
    ESP_LOGI(COMM_TAG, "Inicializando comunicacao serial");
    if (uart_init() != ESP_OK) {
        ESP_LOGE(COMM_TAG, "Falha ao iniciar a UART. Deletando a Task");
        vTaskDelete(NULL);
        return;
    }

    TickType_t last_wake = xTaskGetTickCount();

    while (true) {
        uart_read();

        if (xSemaphoreTake(s_rcmd_mutex, pdMS_TO_TICKS(5)) == pdTRUE) {
            s_rcmd = G_CMD;
            xSemaphoreGive(s_rcmd_mutex);
        }

        data_t snap = {0};
        if (xSemaphoreTake(s_scmd_mutex, pdMS_TO_TICKS(5)) == pdTRUE) {
            snap = s_scmd;
            xSemaphoreGive(s_scmd_mutex);
        }

        uart_send_frame(&snap);

        vTaskDelayUntil(&last_wake, pdMS_TO_TICKS(UART_DELAY));
    }
}

void commands_task(void *pvParameters) {
    init_gpio();
    init_pwm();

    pcnt_unit_handle_t encoder_left  = init_encoder(ENC_LEFT);
    pcnt_unit_handle_t encoder_right = init_encoder(ENC_RIGHT);

    pid_ctrl_block_handle_t pid_left  = init_pid(LEFT);
    pid_ctrl_block_handle_t pid_right = init_pid(RIGHT);

    TickType_t last_wake = xTaskGetTickCount();

    while (true) {
        vTaskDelayUntil(&last_wake, pdMS_TO_TICKS(PID_PERIOD_MS));

        float vel_l = get_encoder_vel(encoder_left);
        float vel_r = get_encoder_vel(encoder_right);
        int32_t ticks_l = get_encoder_position(encoder_left);
        int32_t ticks_r = get_encoder_position(encoder_right);

        if (xSemaphoreTake(s_scmd_mutex, pdMS_TO_TICKS(2)) == pdTRUE) {
            s_scmd.left_data   = vel_l;
            s_scmd.right_data  = vel_r;
            s_scmd.ticks_left  = ticks_l;
            s_scmd.ticks_right = ticks_r;
            xSemaphoreGive(s_scmd_mutex);
        }

        float target_left = 0.0f;
        float target_right = 0.0f;
        if (xSemaphoreTake(s_rcmd_mutex, pdMS_TO_TICKS(2)) == pdTRUE) {
            target_left  = s_rcmd.left_data;
            target_right = s_rcmd.right_data;
            xSemaphoreGive(s_rcmd_mutex);
        }

        if (target_left == 0.0f) {
            pid_stop(pid_left, LEFT);
        } else {
            pid_calculate(pid_left, LEFT, target_left, vel_l);
        }

        if (target_right == 0.0f) {
            pid_stop(pid_right, RIGHT);
        } else {
            pid_calculate(pid_right, RIGHT, target_right, vel_r);
        }
    }
}

esp_err_t init_tasks(void) {
#if SILENCE_LOG
    esp_log_level_set("*", ESP_LOG_NONE);
#endif

    s_rcmd_mutex = xSemaphoreCreateMutex();
    s_scmd_mutex = xSemaphoreCreateMutex();
    if (s_rcmd_mutex == NULL || s_scmd_mutex == NULL) {
        ESP_LOGE(CMD_TAG, "Falha ao criar mutexes");
        return ESP_FAIL;
    }

    if (xTaskCreate(commands_task, "commands_task", 4096, NULL, 5, NULL) != pdPASS) {
        ESP_LOGE(CMD_TAG, "Falha ao criar commands_task");
        return ESP_FAIL;
    }

    if (xTaskCreate(uart_task, "uart_task", 4096, NULL, 4, NULL) != pdPASS) {
        ESP_LOGE(COMM_TAG, "Falha ao criar uart_task");
        return ESP_FAIL;
    }

    return ESP_OK;
}