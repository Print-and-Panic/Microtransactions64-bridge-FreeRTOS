#pragma once

// Set the RP2350 Native USB to Host Mode
#define CFG_TUSB_RHPORT0_MODE   OPT_MODE_HOST

// Enable the Host Stack
#define CFG_TUH_ENABLED         1

// Enable the CDC (Virtual COM Port) Host Driver and FTDI
#define CFG_TUH_CDC             1
#define CFG_TUH_CDC_FTDI        1

// Max concurrent devices (1 is fine for a direct OTG connection)
#define CFG_TUH_DEVICE_MAX      1

// Hubs are usually not needed for a simple point-to-point demo
#define CFG_TUH_HUB             0

// Packet size is 512 bytes
#define CFG_TUH_CDC_TX_BUFSIZE   512
#define CFG_TUH_CDC_RX_BUFSIZE   512


// Set TinyUSB to maximum verbosity. 
// Level 3 will dump every USB packet, descriptor, and negotiation step.
// #define CFG_TUSB_DEBUG 3