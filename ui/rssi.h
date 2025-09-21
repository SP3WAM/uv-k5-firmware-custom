#include <stdint.h>

// Initializes the RSSI mechanism
void rssi_init();

// Adds a new RSSI sample to the observation window
// Expected to be executed every 50ms
void rssi_add(int16_t rssi_value);

// Returns the maximum RSSI value of the observation window
int16_t rssi_get_max();