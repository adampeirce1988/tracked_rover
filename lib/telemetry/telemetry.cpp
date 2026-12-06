
#include <Arduino.h> // remove once hs data is added. 

#include <stdint.h> 
#include "telemetry_types.h"
#include "telemetry_internal.h"
#include "system.h"
#include "network.h"
#include "test.h"
#include "esp_metrics.h"

// store telemetry data
static high_speed_telemetry_data_t hs_telemetry_data; 
static low_speed_telemetry_data_t ls_telemetry_data; 


void telemetry_init(){ 

    // one time called values
    ls_telemetry_data.cpu_frequancy = esp_cpu_frequency();

    // Initialise telemetry values
    ls_telemetry_data.vehicle_state = "BOOTING";
    ls_telemetry_data.battery_voltage = 0.0f;
    ls_telemetry_data.wifi_mode = "UNKNOWN";
    ls_telemetry_data.wifi_signal = 0;

    hs_telemetry_data.acc_x = 0;
    hs_telemetry_data.acc_y = 0;
    hs_telemetry_data.acc_z = 0;
    hs_telemetry_data.gyro_x = 0;
    hs_telemetry_data.gyro_y = 0;
    hs_telemetry_data.gyro_z = 0;

    // Populate available telemetry
    low_speed_telemetry_fetch_data();
    high_speed_telemetry_fetch_data();
    
}

// fetch all telemetry data that requires updating at 4Hz (250ms)
void low_speed_telemetry_fetch_data (){

    ls_telemetry_data.vehicle_state = get_active_vehicle_state_string();           // Change to get vehicle state function 
    ls_telemetry_data.vehicle_state_id = get_active_vehicle_state_uint8_t();       // Get the current vehicle state as numeric value
    ls_telemetry_data.battery_voltage = get_test_battery_voltage();                // Fetch test battey data 
    ls_telemetry_data.wifi_mode = wifi_current_mode();                             // Get the current wifi connection type 
    ls_telemetry_data.wifi_mode_id = wifi_current_mode_id();                       // Get the current numerical wifi mode
    ls_telemetry_data.wifi_signal = wifi_signal_strength();                        // Get wifi signal strength            


    ls_telemetry_data.cpu_tempreture = esp_cpu_temperature(); 
    ls_telemetry_data.free_heep = esp_free_heap(); 
    ls_telemetry_data.min_free_heep = esp_min_free_heap(); 
    ls_telemetry_data.largest_free_meme_chunk = esp_largest_free_mem_block(); 
    ls_telemetry_data.memory_fragmentation = esp_fragmentation(); 
}

// fetch telemetry data at 10Hz (100ms)
void high_speed_telemetry_fetch_data(){
    
    // ESP telemetry 
    hs_telemetry_data.run_time = (millis() / 10) / 100.0f;           
    hs_telemetry_data.esp_min_loop_time = fastest_loop_time();
    hs_telemetry_data.esp_max_loop_time = longest_loop_time(); 
    hs_telemetry_data.esp_avg_loop_time = average_loop_time(); 
    
    // Sensor telemetry 
    hs_telemetry_data.acc_x = random(5, 50);
    hs_telemetry_data.acc_y = random(5, 50);
    hs_telemetry_data.acc_z = random(5, 50);
    hs_telemetry_data.gyro_x = random(5, 50);
    hs_telemetry_data.gyro_y = random(5, 50);
    hs_telemetry_data.gyro_z = random(5, 50);
    
}


// return stored telemetry data as a constant
const low_speed_telemetry_data_t& low_speed_telemetry_get_data(){
    return ls_telemetry_data; 

}

const high_speed_telemetry_data_t& high_speed_telemetry_get_data(){
    return hs_telemetry_data;
}