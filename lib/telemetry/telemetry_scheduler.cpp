#include <stdint.h>
#include <Arduino.h>
#include "json.h"
#include "telemetry_internal.h"
#include "telemetry_types.h"
#include "server.h"

// configure frequancy of timers
constexpr uint16_t HIGH_SPEED_INTERVAL_MS = 100;  //default  value 100ms
constexpr uint16_t LOW_SPEED_INTERVAL_MS = 250;  //deafault value 250ms

// variables for storing the last update time 
uint32_t high_speed_timer = 0;
uint32_t low_speed_timer = 0;

void run_telemetry_scheduler(){

    uint32_t cache_millis = millis();

    // run high speed telemetry 
    if(cache_millis - high_speed_timer >= HIGH_SPEED_INTERVAL_MS)
    {
        
        high_speed_telemetry_fetch_data();

        const high_speed_telemetry_data_t& data = high_speed_telemetry_get_data(); 

        String high_speed_data = generate_hs_telemetry_json_string(data);

        // update the timer 
        high_speed_timer = cache_millis;

        // send the telemetry data to the websocket queue
        web_socket_broadcast_text(high_speed_data.c_str()); 

        //Serial.printf("HS packet size: %u bytes\n", high_speed_data.length()); // temp debug prints packet size of HS Telemetry  
    }

    // run low speed telemetry
    if(cache_millis - low_speed_timer >= LOW_SPEED_INTERVAL_MS){

        low_speed_telemetry_fetch_data(); 

        const low_speed_telemetry_data_t& data = low_speed_telemetry_get_data();

        String low_speed_data = generate_ls_telemetry_json_string(data);
        // core functions go here 
        low_speed_timer = cache_millis; 

        // send the telemetry data to the websocket queue
        web_socket_broadcast_text(low_speed_data.c_str()); 
        
        //Serial.printf("LS packet size: %u bytes\n", low_speed_data.length()); // temp debug prints packet size of LS Telemetry 
    }

}