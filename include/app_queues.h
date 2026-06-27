#pragma once
#include "queue.h"

typedef struct {
    QueueHandle_t coinQueue;
    QueueHandle_t ledQueue;
} AppQueues_t;
