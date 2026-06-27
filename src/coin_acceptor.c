#include "coin_acceptor.h"
#include "pico/stdlib.h"
#include "hardware/uart.h"

#include "app_queues.h"
#include "led_manager.h"

static QueueHandle_t isr_queue_handle = NULL;
static QueueHandle_t led_queue_handle = NULL;

#define COIN_UART uart1
#define COIN_UART_IRQ UART1_IRQ
#define COIN_BAUD_RATE 9600 
#define COIN_TX_PIN 4
#define COIN_RX_PIN 5

void coin_acceptor_init( AppQueues_t *queues) {
    isr_queue_handle = queues->coinQueue; // Store for the ISR
    led_queue_handle = queues->ledQueue; // Store for the ISR

    uart_init(COIN_UART, COIN_BAUD_RATE);
    uart_set_format(COIN_UART, 8, 1, UART_PARITY_EVEN);
    
    gpio_set_function(COIN_TX_PIN, GPIO_FUNC_UART);
    gpio_set_function(COIN_RX_PIN, GPIO_FUNC_UART);
    uart_set_fifo_enabled(COIN_UART, false);
    gpio_disable_pulls(COIN_RX_PIN);
    
    irq_set_priority(COIN_UART_IRQ, 0xFF);

    // Clear the buffer
    while (uart_is_readable(COIN_UART))
    {
        uart_getc(COIN_UART);
    }

    uart_get_hw(COIN_UART)->rsr = 0xFF;
    

    irq_set_exclusive_handler(COIN_UART_IRQ, on_uart_rx);
    irq_set_enabled(COIN_UART_IRQ, true);
    uart_set_irq_enables(COIN_UART, true, false);

    // uart_get_hw(COIN_UART)->imsc |= (UART_UARTIMSC_OEIM_BITS | 
    //                                  UART_UARTIMSC_BEIM_BITS | 
    //                                  UART_UARTIMSC_PEIM_BITS | 
    //                                  UART_UARTIMSC_FEIM_BITS);
}

void on_uart_rx() {
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    LEDCommand_t command;

    if (isr_queue_handle == NULL){ return; }
    if (led_queue_handle == NULL){ return; }

    if (uart_get_hw(COIN_UART)->rsr & 0x0F) {

        // Send error pulses
        command.mode = LED_MODE_BLINK_FAST;
        command.id = LED_ERR_STATUS;
        xQueueSendFromISR(led_queue_handle, &command, &xHigherPriorityTaskWoken);

        // Writing to the register clears all error flags
        uart_get_hw(COIN_UART)->rsr = 0xFF; 
        
        if (uart_is_readable(COIN_UART)) {
            uart_getc(COIN_UART);
        }

    } else {
    
    // Read all available bytes from the hardware FIFO
        while (uart_is_readable(COIN_UART)) {
            uint8_t ch = uart_getc(COIN_UART);

            // Push to the FreeRTOS queue safely from the ISR context
            xQueueSendFromISR(
                isr_queue_handle, 
                &ch, 
                &xHigherPriorityTaskWoken
            );
            command.mode = LED_MODE_OFF;
            command.id = LED_ERR_STATUS;
            xQueueSendFromISR(led_queue_handle, &command, &xHigherPriorityTaskWoken);
            command.mode = LED_MODE_PULSE_ONCE;
            command.id = LED_COIN_EVENT;
            xQueueSendFromISR(led_queue_handle, &command, &xHigherPriorityTaskWoken);
        }
    }

    // If pushing to the queue woke up a high-priority task, force a context switch now
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}