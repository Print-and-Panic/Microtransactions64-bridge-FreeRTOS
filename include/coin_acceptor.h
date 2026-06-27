#pragma once
#include "FreeRTOS.h"
#include "queue.h"
#include "task.h"

#include <stdint.h>

#include "app_queues.h"

// Define the hardware specifics



typedef struct {
    QueueHandle_t tx_queue;
    uint8_t uart_id;
} CoinAcceptor_t;

void coin_acceptor_init(AppQueues_t *queues);
void on_uart_rx();