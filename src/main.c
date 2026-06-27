#include <stdio.h>
#include "pico/stdlib.h"
#include "tusb.h"

// FreeRTOS Includes
#include "FreeRTOS.h"
#include "queue.h"
#include "task.h"

#include "coin_acceptor.h"
#include "led_manager.h"
#include "app_queues.h"

#define COIN_QUEUE_LENGTH 10
#define COIN_ITEM_SIZE    sizeof(uint8_t)

#define LED_QUEUE_LENGTH 5
#define LED_ITEM_SIZE     sizeof(LEDCommand_t)

static uint8_t coinQueueStorage[COIN_QUEUE_LENGTH * COIN_ITEM_SIZE];
static StaticQueue_t coinQueueBuffer;

static uint8_t ledQueueStorage[LED_QUEUE_LENGTH * LED_ITEM_SIZE];
static StaticQueue_t ledQueueBuffer;


void usb_host_task(void *param) {
    (void) param;
    tuh_init(0); // Initialize native USB host

    while (1) {
        tuh_task(); // Keep the TinyUSB host stack alive
        
        // Yield to other tasks so you don't hog the CPU. 
        // 1-2 ticks is usually enough for responsiveness.
        vTaskDelay(pdMS_TO_TICKS(1)); 
    }
}

void everdrive_task(void *param){

    AppQueues_t *queues = (AppQueues_t *) param;
    QueueHandle_t coinQueue = queues->coinQueue;
    QueueHandle_t ledQueue = queues->ledQueue;
    uint8_t coin = 0;

    LEDCommand_t command;
    command.id = LED_USB_STATUS;

    // DMA buffer setup
    //Header
    uint8_t buff[512] = {'D', 'M', 'A', '@'};
    // Datatype 1 Byte
    buff[4] = 0x1;
    // Length 3 bytes (always 1)
    buff[7] = 1;
    // Payload must be even, so skip 2 bytes for footer
    buff[10] = 'C'; // Footer
    buff[11] = 'M'; // Footer
    buff[12] = 'P'; // Footer
    buff[13] = 'H'; // Footer





    xQueueReset(coinQueue);

    while (1) {
        xQueueReceive(coinQueue, &coin, portMAX_DELAY);
        printf("Coin received: %d\n", coin);
        
        buff[8] = coin;

        if(tuh_cdc_mounted(0)) {
            uint32_t bytes_queued = tuh_cdc_write(0, buff, sizeof(buff));
            if (bytes_queued == sizeof(buff))
            {
                tuh_cdc_write_flush(0);
                printf("Data sent successfully\n");
                command.mode = LED_MODE_PULSE_ONCE;
            } else {
                printf("USB TX Error! Only queued %lu bytes.\n", bytes_queued);
                command.mode = LED_MODE_BLINK_FAST;
            }
            
        } else {
            printf("Everdrive not mounted\n");
        }
        xQueueSend(ledQueue, &command, pdMS_TO_TICKS(10));
    }
}

void test_coin_task(void *param){
    QueueHandle_t coinQueue = (QueueHandle_t) param;
    uint8_t coin = 25;

    while (1)
    {
        xQueueSend(coinQueue, &coin, portMAX_DELAY);
        vTaskDelay(pdMS_TO_TICKS(10000));
    }
}

// void error_task(void *param) {
// }


static AppQueues_t appQueues;

// ----------------------------------------------------------------------
// MAIN: Setup and Handover
// ----------------------------------------------------------------------
int main() {
    // Initialize Pico's standard I/O (so printf works over USB/UART)
    stdio_init_all();
    
    // Give the serial monitor 2 seconds to connect before blasting text
    sleep_ms(2000); 
    printf("\n--- Microtransactions64 RTOS Booting ---\n");
    printf("\nCreating Queues...\n");
    QueueHandle_t coinQueue = xQueueCreateStatic(
        COIN_QUEUE_LENGTH,
        COIN_ITEM_SIZE,
        coinQueueStorage,
        &coinQueueBuffer
    );
    QueueHandle_t ledQueue = xQueueCreateStatic(
        LED_QUEUE_LENGTH,
        LED_ITEM_SIZE,
        ledQueueStorage,
        &ledQueueBuffer
    );

    
    appQueues.coinQueue = coinQueue;
    appQueues.ledQueue = ledQueue;
        
    printf("Creating Tasks...\n");
    printf("Initializing Coin Acceptor...\n");
    coin_acceptor_init(&appQueues);

    printf("Initializing USB Host\n");
    xTaskCreate(usb_host_task, "USB_Host", 2048, NULL, configMAX_PRIORITIES - 1, NULL);
    xTaskCreate(everdrive_task, "Everdrive", 2048, (void *) &appQueues, 1, NULL);

    printf("Initializing LED Manager...\n");
    xTaskCreate(led_manager_task, "LED_Manager", 2048, (void *) ledQueue, 1, NULL);

    // xTaskCreate(test_coin_task, "test", 2048, (void *) coinQueue, 2, NULL);


    printf("Tasks created. Starting FreeRTOS Scheduler...\n");

    LEDCommand_t command;
    command.id = LED_SYS_STATUS;
    command.mode = LED_MODE_BLINK_SLOW;
    xQueueSend(ledQueue, &command, portMAX_DELAY);

    // Hand over control to FreeRTOS
    // Once this is called, main() stops executing, and the tasks take over.
    vTaskStartScheduler();

    // We should never reach this line
    for (;;) {
        // If the code gets here, it means FreeRTOS ran out of RAM 
        // while trying to start the scheduler.
    }
    
    return 0;
}




// ----------------------------------------------------------------------
// FreeRTOS Error Hooks
// ----------------------------------------------------------------------
// extern "C" is required so FreeRTOS (written in C) can find these functions
// compiled by the C++ compiler.

void vApplicationMallocFailedHook(void) {
    // Called if a call to pvPortMalloc() fails because there is insufficient
    // free memory available in the FreeRTOS heap.
    printf("\n\n*** FATAL ERROR: FreeRTOS Malloc Failed ***\n");
    
    // The Pico SDK panic function halts the processor and blinks the LED rapidly
    panic("Malloc Failed"); 
}

void vApplicationStackOverflowHook(TaskHandle_t pxTask, char *pcTaskName) {
    // Called if the stack associated with a task overflows.
    // pcTaskName will print the exact name of the task that crashed!
    printf("\n\n*** FATAL ERROR: FreeRTOS Stack Overflow ***\n");
    printf("Task that crashed: %s\n", pcTaskName);
    
    panic("Stack Overflow");
}


/* ----------------------------------------------------------------------
 * FreeRTOS Interrupt Routing (The Naked Branch Method)
 * ---------------------------------------------------------------------- */
// Tell C++ to look for the modern Cortex-M33 FreeRTOS names
// extern void SVC_Handler(void);
// extern void PendSV_Handler(void);
// extern void SysTick_Handler(void);