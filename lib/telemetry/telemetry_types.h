#ifndef TELEMETRY_TYPES_H
#define TELEMETRY_TYPES_H

#include <stdint.h> 
#include "system.h"

struct low_speed_telemetry_data_t {
    const char* vehicle_state = "UNKNOWN";
    uint8_t vehicle_state_id = 0; 
    float battery_voltage = 0.00f; 

    int8_t wifi_signal = 0; 
    const char* wifi_mode = "---";  
    uint8_t wifi_mode_id = 0;
    uint8_t connected_clients = 0; 

    uint8_t cpu_frequency = 0; 
    float cpu_temperature = 0; 
    uint32_t free_heap = 0; 
    uint32_t min_free_heap = 0; 
    uint32_t largest_free_mem_block = 0; 
    uint8_t memory_fragmentation = 0; 

};

struct high_speed_telemetry_data_t {

    //ESP32 
    float run_time = 0.0; 
    uint32_t esp_min_loop_time = 0; 
    uint32_t esp_max_loop_time = 0; 
    uint32_t esp_avg_loop_time = 0; 

    // accelerometer 
    float acc_x = 0.0f; 
    float acc_y = 0.0f;
    float acc_z = 0.0f;

    // gyroscope 
    float gyro_x = 0.0f;
    float gyro_y = 0.0f;
    float gyro_z = 0.0f;


};


#endif