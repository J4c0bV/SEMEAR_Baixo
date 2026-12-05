#include "motor.h"

static esp_err_t motor_set_forward(motor_side_t motor)
{
    ESP_ERROR_CHECK(gpio_set_level(MOTOR_INPUT_1(motor), LOW));
    ESP_ERROR_CHECK(gpio_set_level(MOTOR_INPUT_2(motor), HIGH));
    return ESP_OK;
}

static esp_err_t motor_set_backward(motor_side_t motor)
{
    ESP_ERROR_CHECK(gpio_set_level(MOTOR_INPUT_1(motor), HIGH));
    ESP_ERROR_CHECK(gpio_set_level(MOTOR_INPUT_2(motor), LOW));
    return ESP_OK;
}

static esp_err_t motor_set_brake(motor_side_t motor)
{
    // TB6612: IN1 = IN2 = HIGH -> freio (curto)
    ESP_ERROR_CHECK(gpio_set_level(MOTOR_INPUT_1(motor), HIGH));
    ESP_ERROR_CHECK(gpio_set_level(MOTOR_INPUT_2(motor), HIGH));
    return ESP_OK;
}

void init_gpio(void)
{
    // O STBY precisa ser configurado como saída ANTES de mudar o nível
    ESP_ERROR_CHECK(gpio_reset_pin(STBY_PIN));
    ESP_ERROR_CHECK(gpio_set_direction(STBY_PIN, GPIO_MODE_OUTPUT));
    ESP_ERROR_CHECK(gpio_set_level(STBY_PIN, 1)); // tira o driver do standby

    // Motor esquerdo (o pino de PWM é configurado pelo LEDC em init_pwm)
    ESP_ERROR_CHECK(gpio_reset_pin(INPUT_LEFT_1));
    ESP_ERROR_CHECK(gpio_reset_pin(INPUT_LEFT_2));
    ESP_ERROR_CHECK(gpio_set_direction(INPUT_LEFT_1, GPIO_MODE_OUTPUT));
    ESP_ERROR_CHECK(gpio_set_direction(INPUT_LEFT_2, GPIO_MODE_OUTPUT));

    // Motor direito
    ESP_ERROR_CHECK(gpio_reset_pin(INPUT_RIGHT_1));
    ESP_ERROR_CHECK(gpio_reset_pin(INPUT_RIGHT_2));
    ESP_ERROR_CHECK(gpio_set_direction(INPUT_RIGHT_1, GPIO_MODE_OUTPUT));
    ESP_ERROR_CHECK(gpio_set_direction(INPUT_RIGHT_2, GPIO_MODE_OUTPUT));
}

void init_pwm(void)
{
    ledc_timer_config_t ledc_timer = {
        .speed_mode      = LEDC_MODE,
        .timer_num       = LEDC_TIMER,
        .duty_resolution = LEDC_DUTY_RES,
        .freq_hz         = LEDC_FREQUENCY,
        .clk_cfg         = LEDC_AUTO_CLK
    };
    ESP_ERROR_CHECK(ledc_timer_config(&ledc_timer));

    ledc_channel_config_t ledc_left_channel = {
        .speed_mode = LEDC_MODE,
        .channel    = LEDC_CHANNEL_LEFT,
        .timer_sel  = LEDC_TIMER,
        .intr_type  = LEDC_INTR_DISABLE,
        .gpio_num   = LEDC_OUTPUT_LEFT,
        .duty       = 0,
        .hpoint     = 0,
    };
    ESP_ERROR_CHECK(ledc_channel_config(&ledc_left_channel));

    ledc_channel_config_t ledc_right_channel = {
        .speed_mode = LEDC_MODE,
        .channel    = LEDC_CHANNEL_RIGHT,
        .timer_sel  = LEDC_TIMER,
        .intr_type  = LEDC_INTR_DISABLE,
        .gpio_num   = LEDC_OUTPUT_RIGHT,
        .duty       = 0,
        .hpoint     = 0,
    };
    ESP_ERROR_CHECK(ledc_channel_config(&ledc_right_channel));
}

esp_err_t update_motor(motor_side_t motor, int u)
{
    if (u > MOTOR_MAX_DUTY) {
        u = MOTOR_MAX_DUTY;
    } else if (u < -MOTOR_MAX_DUTY) {
        u = -MOTOR_MAX_DUTY;
    }

    if (u > 0) {
        motor_set_forward(motor);
    } else if (u < 0) {
        motor_set_backward(motor);
    } else {
        motor_set_brake(motor);
    }

    ESP_ERROR_CHECK(ledc_set_duty(LEDC_MODE, MOTOR_CHANNEL(motor), abs(u)));
    ESP_ERROR_CHECK(ledc_update_duty(LEDC_MODE, MOTOR_CHANNEL(motor)));

    return ESP_OK;
}