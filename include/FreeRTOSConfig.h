#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

/* -----------------------------------------------------------
 * Core FreeRTOS System Settings
 * ----------------------------------------------------------- */
#define configUSE_PREEMPTION                    1
#define configUSE_TIME_SLICING                  1
#define configUSE_IDLE_HOOK                     0
#define configUSE_TICK_HOOK                     0
#define configCPU_CLOCK_HZ                      ( 150000000 ) /* Default RP2350 clock speed */
#define configTICK_RATE_HZ                      ( ( TickType_t ) 1000 ) /* 1ms tick rate */
#define configMAX_PRIORITIES                    ( 5 )
#define configMINIMAL_STACK_SIZE                ( 256 )
#define configMAX_TASK_NAME_LEN                 ( 16 )
#define configUSE_TRACE_FACILITY                1
#define configUSE_16_BIT_TICKS                  0
#define configIDLE_SHOULD_YIELD                 1
#define configUSE_MUTEXES                       1
#define configUSE_RECURSIVE_MUTEXES             1
#define configUSE_COUNTING_SEMAPHORES           1

/* -----------------------------------------------------------
 * SMP (Symmetric Multiprocessing) Settings - CRITICAL for RP2350
 * ----------------------------------------------------------- */
// #define configNUM_CORES                         2
// #define configTICK_CORE                         0
// #define configRUN_MULTIPLE_PRIORITIES           1
// #define configUSE_CORE_AFFINITY                 1

/* -----------------------------------------------------------
 * Memory Management (Heap)
 * ----------------------------------------------------------- */
#define configSUPPORT_STATIC_ALLOCATION         1
#define configKERNEL_PROVIDED_STATIC_MEMORY     1 // Use default implementation of GetIdleTaskMemory
#define configTIMER_TASK_STACK_DEPTH            configMINIMAL_STACK_SIZE
#define configSUPPORT_DYNAMIC_ALLOCATION        1
#define configTOTAL_HEAP_SIZE                   ( 64 * 1024 ) /* 64KB for RTOS tasks */

/* -----------------------------------------------------------
 * Debugging and Hooks
 * ----------------------------------------------------------- */
#define configCHECK_FOR_STACK_OVERFLOW          2
#define configUSE_MALLOC_FAILED_HOOK            1

/* -----------------------------------------------------------
 * RP2350 Specific Settings
 * ----------------------------------------------------------- */
#define configENABLE_FPU                        1           
#define configENABLE_MPU                        0                      
#define configENABLE_TRUSTZONE                  0
#define configRUN_FREERTOS_SECURE_ONLY              1
#define configMAX_SYSCALL_INTERRUPT_PRIORITY     0
#define configUSE_MALLOC_FAILED_HOOK          1

/* -----------------------------------------------------------
 * Cortex-M NVIC Interrupt Priorities (CRITICAL)
 * ----------------------------------------------------------- */
// The RP2350 has 16 interrupt priority levels (4 bits)
#define configPRIO_BITS                             4

// The lowest priority level (15)
#define configLIBRARY_LOWEST_INTERRUPT_PRIORITY     15

// The highest priority level that FreeRTOS is allowed to mask (5)
#define configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY 5

// Bit-shifted macros required by the FreeRTOS Cortex-M port
#define configKERNEL_INTERRUPT_PRIORITY \
    ( configLIBRARY_LOWEST_INTERRUPT_PRIORITY << (8 - configPRIO_BITS) )

#define configMAX_SYSCALL_INTERRUPT_PRIORITY \
    ( configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY << (8 - configPRIO_BITS) )

/* -----------------------------------------------------------
 * Hardware Interrupt Routing (CRITICAL FOR ARM CORTEX-M)
 * Maps FreeRTOS port functions to the Pico SDK's vector table
 * ----------------------------------------------------------- */
// #define vPortSVCHandler         isr_svcall
// #define xPortPendSVHandler      isr_pendsv
// #define xPortSysTickHandler     isr_systick

#define SVC_Handler         isr_svcall
#define PendSV_Handler      isr_pendsv
#define SysTick_Handler     isr_systick
/* -----------------------------------------------------------
 * FreeRTOS API Inclusions
 * Set to 1 to enable the specific API function, 0 to disable
 * ----------------------------------------------------------- */
#define INCLUDE_vTaskPrioritySet                1
#define INCLUDE_uxTaskPriorityGet               1
#define INCLUDE_vTaskDelete                     1
#define INCLUDE_vTaskSuspend                    1
#define INCLUDE_vTaskDelayUntil                 1
#define INCLUDE_vTaskDelay                      1
#define INCLUDE_xTaskGetSchedulerState          1
#define INCLUDE_xTaskGetCurrentTaskHandle       1
#define INCLUDE_uxTaskGetStackHighWaterMark     1

#endif /* FREERTOS_CONFIG_H */