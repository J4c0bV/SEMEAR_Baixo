#include "encoder.h"

pcnt_unit_handle_t selected_encoder_L = NULL;
pcnt_unit_handle_t selected_encoder_R = NULL;

// Última contagem lida, para calcular a diferença sem zerar o contador
static int last_count_L = 0;
static int last_count_R = 0;

pcnt_unit_handle_t init_encoder(encoder_side_t side)
{
    pcnt_unit_handle_t side_handler = NULL;
    pcnt_channel_handle_t pcnt_chan_a = NULL;
    pcnt_channel_handle_t pcnt_chan_b = NULL;

    // Unidade com limites máximo e mínimo de contagem
    pcnt_unit_config_t unit_config = {
        .high_limit = PCNT_HIGH_LIMIT,
        .low_limit  = PCNT_LOW_LIMIT,
    };
    ESP_ERROR_CHECK(pcnt_new_unit(&unit_config, &side_handler));

    // Filtro de glitch (ns)
    pcnt_glitch_filter_config_t filter_config = {
        .max_glitch_ns = 1000,
    };
    ESP_ERROR_CHECK(pcnt_unit_set_glitch_filter(side_handler, &filter_config));

    // Canal A: borda no pino A, nível no pino B
    pcnt_chan_config_t chan_a_config = {
        .edge_gpio_num  = ENCODER_INPUT_A(side),
        .level_gpio_num = ENCODER_INPUT_B(side),
    };
    ESP_ERROR_CHECK(pcnt_new_channel(side_handler, &chan_a_config, &pcnt_chan_a));

    // Canal B: borda no pino B, nível no pino A
    pcnt_chan_config_t chan_b_config = {
        .edge_gpio_num  = ENCODER_INPUT_B(side),
        .level_gpio_num = ENCODER_INPUT_A(side),
    };
    ESP_ERROR_CHECK(pcnt_new_channel(side_handler, &chan_b_config, &pcnt_chan_b));

    // Ações de decodificação em quadratura
    ESP_ERROR_CHECK(pcnt_channel_set_edge_action(pcnt_chan_a,
        PCNT_CHANNEL_EDGE_ACTION_DECREASE, PCNT_CHANNEL_EDGE_ACTION_INCREASE));
    ESP_ERROR_CHECK(pcnt_channel_set_level_action(pcnt_chan_a,
        PCNT_CHANNEL_LEVEL_ACTION_KEEP, PCNT_CHANNEL_LEVEL_ACTION_INVERSE));

    ESP_ERROR_CHECK(pcnt_channel_set_edge_action(pcnt_chan_b,
        PCNT_CHANNEL_EDGE_ACTION_INCREASE, PCNT_CHANNEL_EDGE_ACTION_DECREASE));
    ESP_ERROR_CHECK(pcnt_channel_set_level_action(pcnt_chan_b,
        PCNT_CHANNEL_LEVEL_ACTION_KEEP, PCNT_CHANNEL_LEVEL_ACTION_INVERSE));

    // Inicia o hardware PCNT
    ESP_ERROR_CHECK(pcnt_unit_enable(side_handler));
    ESP_ERROR_CHECK(pcnt_unit_clear_count(side_handler));
    ESP_ERROR_CHECK(pcnt_unit_start(side_handler));

    // Guarda o handle global e zera a referência de contagem
    if (side == ENC_LEFT) {
        selected_encoder_L = side_handler;
        last_count_L = 0;
    } else {
        selected_encoder_R = side_handler;
        last_count_R = 0;
    }

    return side_handler;
}

int get_encoder_vel(pcnt_unit_handle_t handler)
{
    int now = 0;
    ESP_ERROR_CHECK(pcnt_unit_get_count(handler, &now));

    int *last = (handler == selected_encoder_L) ? &last_count_L : &last_count_R;

    int delta = now - *last;
    *last = now;

    // Quando o PCNT bate no limite, ele volta a 0: corrige o salto
    if (delta < -(PCNT_HIGH_LIMIT / 2)) {
        delta += PCNT_HIGH_LIMIT;   // estourou o limite superior
    } else if (delta > (PCNT_HIGH_LIMIT / 2)) {
        delta -= PCNT_HIGH_LIMIT;   // estourou o limite inferior
    }

    return delta;
}

int get_encoder_position(pcnt_unit_handle_t handler)
{
    int count = 0;
    ESP_ERROR_CHECK(pcnt_unit_get_count(handler, &count));
    return count;
}