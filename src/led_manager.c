#include <stdio.h>
#include "led_manager.h"
#include "pico/stdlib.h"

static const uint physical_pins[LED_MAX_COUNT] = {
    6,7,8,9
};

static const char *led_descriptions[LED_MAX_COUNT] = {
    "System Status",
    "Error Status",
    "Coin Event",
    "USB Status"
};

static const char *mode_descriptions[LED_MAX_MODES_COUNT] = {
    "OFF",
    "ON",
    "BLINK_SLOW",
    "BLINK_FAST",
    "PULSE ONCE"
};

typedef struct {
    LEDMode_t current_mode;
    TickType_t last_toggle_time;
    bool pin_state;
} LEDState_t;

void led_manager_task(void *param) {
    // Queue setup
    QueueHandle_t commandQueue = (QueueHandle_t) param;
    LEDCommand_t command;

    // LED initialization
    LEDState_t led_states[LED_MAX_COUNT] = {0};
    for (int i = 0; i < LED_MAX_COUNT; i++)
    {
        gpio_init(physical_pins[i]);
        gpio_set_dir(physical_pins[i], GPIO_OUT);
        gpio_put(physical_pins[i], 0);

        led_states[i].current_mode = LED_MODE_OFF;
        led_states[i].pin_state = false;
    }
    


    while (1) {
        if (xQueueReceive(commandQueue, &command, pdMS_TO_TICKS(10)) == pdTRUE) {
            // Handle the command
            if (command.id < LED_MAX_COUNT) {
                led_states[command.id].current_mode = command.mode;
                led_states[command.id].last_toggle_time = xTaskGetTickCount();

                printf("LED %s command received: mode=%s\n", 
                    led_descriptions[ command.id], mode_descriptions[ command.mode]);

                // Apply static modes immediately
                switch (command.mode)
                {
                case LED_MODE_ON:
                    led_states[command.id].pin_state = true;
                    gpio_put(physical_pins[command.id], 1);
                    break;
                case LED_MODE_OFF:
                    led_states[command.id].pin_state = false;
                    gpio_put(physical_pins[command.id], 0);
                    break;
                case LED_MODE_PULSE_ONCE:
                    led_states[command.id].pin_state = true;
                    gpio_put(physical_pins[command.id], 1);
                    break;
                default:
                    break;
                }
            }

        }

        TickType_t now = xTaskGetTickCount();
        for (int i = 0; i < LED_MAX_COUNT; i++) {
            LEDState_t *led = &led_states[i];
            uint32_t interval = 0;

            if (led->current_mode == LED_MODE_BLINK_FAST) interval = LED_BLINK_FAST_INTERVAL;
            if (led->current_mode == LED_MODE_BLINK_SLOW) interval = LED_BLINK_SLOW_INTERVAL;

            if (interval > 0)
            {
                if ((now - led->last_toggle_time) > pdMS_TO_TICKS(interval))
                {
                    led->pin_state = !led->pin_state;
                    gpio_put(physical_pins[i], led->pin_state);
                    led->last_toggle_time = now;
                }
            }

            if (led->current_mode == LED_MODE_PULSE_ONCE)
            {
                if (led->pin_state && (now - led->last_toggle_time) > pdMS_TO_TICKS(LED_BLINK_PULSE_INTERVAL))
                {
                    led->pin_state = false;
                    gpio_put(physical_pins[i], led->pin_state);
                    led->current_mode = LED_MODE_OFF;
                }
                
            }
            
        }

    }

}
