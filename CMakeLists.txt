cmake_minimum_required(VERSION 4.3.2)
include(FetchContent)

set(PICO_BOARD pico2_w)
set(PICO_PLATFORM rp2350-arm-s)

# Initialize the Pico SDK
include(pico_sdk_import.cmake)

# Create a static library instead of an executable when testing project
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
project(Microtransactions64 C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

FetchContent_Declare( freertos_kernel
  GIT_REPOSITORY https://github.com/raspberrypi/FreeRTOS-Kernel
  GIT_TAG        main #Note: Best practice to use specific git-hash or tagged version
)


add_library(freertos_config INTERFACE)

target_include_directories(freertos_config SYSTEM
INTERFACE
include
)

target_compile_definitions(freertos_config
INTERFACE
projCOVERAGE_TEST=0
)

set(FREERTOS_PORT "GCC_ARM_CM33_NTZ_NONSECURE" CACHE STRING "FreeRTOS Port" FORCE)
set(FREERTOS_HEAP "4" CACHE STRING "FreeRTOS Heap" FORCE)


FetchContent_MakeAvailable(freertos_kernel)

# Initialize the SDK
pico_sdk_init()

# Define your executable
add_executable(microtransaction_firmware src/main.c)

target_sources(microtransaction_firmware PRIVATE
    # src/UsbProducer.cpp
    src/coin_acceptor.c
    src/led_manager.c 
)

target_include_directories(microtransaction_firmware PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

pico_enable_stdio_usb(microtransaction_firmware 0)

pico_enable_stdio_uart(microtransaction_firmware 1)

# Link everything together
target_link_libraries(microtransaction_firmware
    pico_stdlib
    hardware_uart
    hardware_irq
    freertos_kernel
    # tinyusb_device
    # tinyusb_board
    tinyusb_host
)


# Generate UF2 file for dragging and dropping onto the Pico
pico_add_extra_outputs(microtransaction_firmware)