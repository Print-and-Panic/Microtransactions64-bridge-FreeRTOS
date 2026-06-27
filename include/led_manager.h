#pragma once

#include "FreeRTOS.h"
#include "queue.h"

#define LED_BLINK_FAST_INTERVAL 100
#define LED_BLINK_SLOW_INTERVAL 500
#define LED_BLINK_PULSE_INTERVAL 250

// Logical LEDs
typedef enum {
    LED_SYS_STATUS,
    LED_ERR_STATUS,
    LED_COIN_EVENT,
    LED_USB_STATUS,

    LED_MAX_COUNT
} LED_ID_t;

typedef enum {
    LED_MODE_OFF,
    LED_MODE_ON,
    LED_MODE_BLINK_SLOW,
    LED_MODE_BLINK_FAST,
    LED_MODE_PULSE_ONCE,
    
    LED_MAX_MODES_COUNT
} LEDMode_t;

typedef struct {
    LED_ID_t id;
    LEDMode_t mode;
} LEDCommand_t;

void led_manager_task(void *param);