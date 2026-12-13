#ifndef TELEMETRY_FIELDS_H
#define TELEMETRY_FIELDS_H

#include <stdint.h>


#define TELEMETRY_FIELDS(X) \
    /* Vehicle state */ \
    X(ls, A01, vehicle_state, const char*)\
    X(ls, A02, vehicle_state_id, uint8_t)\
    /* Battery */ \
    X(ls, B01, battery_voltage, float)\
    /* WiFi */ \
    X(ls, C01, wifi_signal, int8_t)\
    X(ls, C02, wifi_mode, const char*)\
    X(ls, C03, wifi_mode_id, uint8_t)\
    X(ls, C04, connected_clients, uint8_t)\
    /* ESP32 */ \
    X(hs, D01, run_time, float)\
    X(hs, D02, esp_min_loop_time, uint32_t)\
    X(hs, D03, esp_max_loop_time, uint32_t)\
    X(hs, D04, esp_avg_loop_time, uint32_t)\
    X(ls, D05, cpu_frequency, uint8_t)\
    X(ls, D06, cpu_temperature, float)\
    X(ls, D07, free_heap, uint32_t)\
    X(ls, D08, min_free_heap, uint32_t)\
    X(ls, D09, largest_free_mem_block, uint32_t)\
    X(ls, D10, memory_fragmentation, uint8_t)\
    \
    /* Arduino Mega */ \
    /*X(ls, E01, reserved, type)*/ \
    \
    /* MPU6050 */ \
    X(hs, F01, acc_x, float)\
    X(hs, F02, acc_y, float)\
    X(hs, F03, acc_z, float)\
    X(hs, F04, gyro_x, float)\
    X(hs, F05, gyro_y, float)\
    X(hs, F06, gyro_z, float)


#endif