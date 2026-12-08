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

    uint32_t cpu_frequancy = 0; 
    float cpu_tempreture = 0; 
    uint32_t free_heep = 0; 
    uint32_t min_free_heep = 0; 
    uint32_t largest_free_meme_chunk = 0; 
    uint8_t memory_fragmentation = 0; 


};

struct high_speed_telemetry_data_t {

    //ESP32 
    float run_time = 0.0; 
    uint32_t esp_min_loop_time = 0; 
    uint32_t esp_max_loop_time = 0; 
    uint32_t esp_avg_loop_time = 0; 

    // accelerometer 
    uint16_t acc_x = 0; 
    uint16_t acc_y = 0;
    uint16_t acc_z = 0;
    // gyroscope 
    uint16_t gyro_x = 0;
    uint16_t gyro_y = 0;
    uint16_t gyro_z = 0;


};


#endif