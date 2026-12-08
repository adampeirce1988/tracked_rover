

#include <stdint.h> 
#include <Arduino.h>
#include <math.h>
#include "esp_metrics.h"


// ================================================================
// Configuration
// ================================================================

constexpr uint8_t LOOP_BUFFER_LEN = 20; 
constexpr uint8_t TEMP_BUFFER_LEN = 20;  
constexpr uint32_t LOGGING_START_DELAY_US = 5000000;

// ================================================================
// Variables 
// ================================================================


// Loop timing metrics 
uint32_t min_loop_time_us = UINT32_MAX;
uint32_t max_loop_time_us = 0;
uint32_t average_loop_time_us = 0; 

uint32_t loop_sum = 0;

uint32_t last_loop_timestamp = 0; 

uint32_t loop_ring_buffer[LOOP_BUFFER_LEN] = {};
uint8_t loop_buffer_head = 0;
uint8_t loop_buffer_count = 0; 


uint32_t logging_start_timestamp = 0;
bool logging_started = false; 
bool first_loop_sample = true; 


// temp metrics
float temp_ring_buffer[TEMP_BUFFER_LEN] = {}; 
uint8_t temp_buffer_head = 0; 
uint8_t temp_buffer_count = 0; 

float temp_sum = 0;


// ================================================================
// Main controler 
// ================================================================

void record_loop_time(){

    // Cache the current time stamp in micros
    uint32_t loop_timestamp = micros(); 

    // Wait 5 seconds before logging loop times to allow for setup
    if(!logging_started){

        if(loop_timestamp < LOGGING_START_DELAY_US){
            return; 
        } 

        logging_started = true; 

        // Initialise timestamp for first measurement
        last_loop_timestamp = loop_timestamp;

        return; 
    }

    // Calculate the loop time 
    uint32_t loop_time = loop_timestamp - last_loop_timestamp;

    // Update the minimum loop time 
    if(loop_time < min_loop_time_us){
        min_loop_time_us = loop_time; 
    }

    // Update the maximum loop time
    if(loop_time > max_loop_time_us){
        max_loop_time_us = loop_time;
    }

    // Add samples untill the buffer is full 
    if(loop_buffer_count < LOOP_BUFFER_LEN){ 

        loop_ring_buffer[loop_buffer_count] = loop_time; 
        loop_buffer_count ++; 

        loop_sum += loop_time; 

    }
    else{
        // remove the oldest value from the loop sum 
        loop_sum -= loop_ring_buffer[loop_buffer_head]; 

        // Add the new value to the buffer
        loop_ring_buffer[loop_buffer_head] = loop_time;

        // add then new value to the roling sum 
        loop_sum += loop_time; 
    }

    // increment the buffer head
    loop_buffer_head = (loop_buffer_head + 1) % LOOP_BUFFER_LEN;

    // calculate the average loop time
    average_loop_time_us = loop_sum / loop_buffer_count; 

    // store the last loop time stamp 
    last_loop_timestamp = loop_timestamp;

    return; 
}


// ========================================
// Retrieve metrics
// ========================================

uint32_t average_loop_time(){
    return average_loop_time_us;
}

uint32_t fastest_loop_time(){
    return min_loop_time_us; 
}

uint32_t longest_loop_time(){
    return max_loop_time_us;
}

uint32_t esp_cpu_frequency(){
    return getCpuFrequencyMhz();
}

float esp_cpu_temperature(){

    float current_tempreture = temperatureRead();

    // populate the ring buffer
    if(temp_buffer_count < TEMP_BUFFER_LEN){
        temp_ring_buffer[temp_buffer_count] = current_tempreture; 
        temp_sum += current_tempreture; 
        temp_buffer_count++; 
    }
    else{
      
        temp_sum -= temp_ring_buffer[temp_buffer_head];               // Remove the oldest value 
        temp_sum += current_tempreture;                               // Add the newest value
        temp_ring_buffer[temp_buffer_head] = current_tempreture;      // Store the newest value 
    }

    temp_buffer_head = (temp_buffer_head + 1) % TEMP_BUFFER_LEN;      // Increment the ringbuffer and handle wrap around/ 

    // return the smoothed value
    return roundf((temp_sum / temp_buffer_count) * 10.0f) / 10.0f;
}

uint8_t esp_cpu0_utilisation(){  // no native mechanisiam to fetch 
    return 0;
}

uint8_t esp_cpu1_utilisation(){  // no native mechanisiam to fetch 
    return 0;
}

uint32_t esp_free_heap(){
    return ESP.getFreeHeap();
}

uint32_t esp_min_free_heap(){
    return ESP.getMinFreeHeap();
}


uint32_t esp_largest_free_mem_block(){
    return ESP.getMaxAllocHeap(); 
}

uint8_t esp_fragmentation(){
    // check what memory is avaliable
    uint32_t free_heap = ESP.getFreeHeap();
     
    // prevent 0 division errors
    if(free_heap == 0){
        // log an error here 
        return 100; 
    }

    // find the biggest chunk avaliable
    uint32_t max_avaliable_heap = ESP.getMaxAllocHeap(); 

    // calculate the fragmentatiob percentage (0 = good / 100 = out of memeory)
    uint8_t fragmentation_percentage = 100 - (max_avaliable_heap * 100) / free_heap;

    return fragmentation_percentage; 

}