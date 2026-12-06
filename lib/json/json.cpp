

#include <ArduinoJson.h>
#include "telemetry_types.h"


// generates a telemetry json string
String generate_ls_telemetry_json_string(const low_speed_telemetry_data_t& data){

    JsonDocument doc;

    doc["type"] = "ls_telemetry";
    doc["vehicle_status"] = data.vehicle_state; 
    doc["vehicle_status_id"] = data.vehicle_state_id; 
    doc["battery_voltage"] = data.battery_voltage; 
    doc["wifi_mode"] = data.wifi_mode;
    doc["wifi_mode_id"] = data.wifi_mode_id;
    doc["wifi_signal"] = data.wifi_signal;
    doc["ESP_cpu_frq"] = data.cpu_frequancy;
    doc["ESP_cpu_temp"] = data.cpu_tempreture;
    doc["ESP_free_heap"] = data.free_heep;
    doc["ESP_min_heap"] = data.min_free_heep;
    doc["ESP_max_mem"]= data.largest_free_meme_chunk;
    doc["ESP_frag"] = data.memory_fragmentation; 
    String json_output; 

    serializeJson(doc, json_output);

    return json_output; 
}


String generate_hs_telemetry_json_string(const high_speed_telemetry_data_t& data){ 

    JsonDocument doc; 

    doc["type"] = "hs_telemetry";   

    doc["ESP_runtime"] = data.run_time; 
    doc["ESP_min_loop"] = data.esp_min_loop_time;
    doc["ESP_max_loop"] = data.esp_max_loop_time; 
    doc["ESP_avg_loop"] = data.esp_avg_loop_time;

    doc["acc_x"] = "0.12";          // (m/s2) 
    doc["acc_y"] = "-0.48";         // (m/s2) 
    doc["acc_z"] = "9.72";          // (m/s2) 

    doc["gyro_x"] = "12.5";         // (°/s)
    doc["gyro_y"] = "-8.3";         // (°/s)
    doc["gyro_z"] = "32.7";         // (°/s)

    String json_output; 

    serializeJson(doc, json_output);

    return json_output;
}