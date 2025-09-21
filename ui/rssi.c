#include "rssi.h"

#define MIN_RSSI -255
#define BUFFER_SIZE 26  // 26 samples with 50ms between samples works fine: RSSI is stable on the screen
                        // 20 samples with 50ms between samples is to small: RSSI not stable on the screen
                        // 32 samples with 50ms between samples works fine: RSSI is stable on the screen 

// A definition of circular buffer. Samples are overwitten automatically. 
typedef struct 
{
    int16_t buffer[BUFFER_SIZE];  // Stores RSSI values
    uint8_t index;                // Current write position
} RSSIBuffer;

RSSIBuffer rssi_buffer;

// Initilises the internal observation window
void rssi_init() 
{
    for (int i = 0; i < BUFFER_SIZE; i++) 
    {
        rssi_buffer.buffer[i] = MIN_RSSI;  // Set to minimal possible value
    }
    rssi_buffer.index = 0;
}

// Adds RSSI sample to the internal observation window's buffer
void rssi_add(int16_t rssi_value) 
{
    rssi_buffer.buffer[rssi_buffer.index] = rssi_value;
    rssi_buffer.index = (rssi_buffer.index + 1) % BUFFER_SIZE;  // Wrap around
}

// Gets max RSSI value from the internal observation window's buffer
int16_t rssi_get_max() 
{
    int16_t max_val = MIN_RSSI;

    for (uint8_t i = 0; i < BUFFER_SIZE; i++) 
    {
        if (rssi_buffer.buffer[i] > max_val) 
        {
            max_val = rssi_buffer.buffer[i];
        }
    }

    return max_val;
}