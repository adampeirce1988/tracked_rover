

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
    doc["ws_clients"] = data.connected_clients;
    doc["esp_cpu_frq"] = data.cpu_frequency;
    doc["esp_cpu_temp"] = data.cpu_temperature;
    doc["esp_free_heap"] = data.free_heap;
    doc["esp_min_heap"] = data.min_free_heap;
    doc["esp_max_mem"]= data.largest_free_mem_block;
    doc["esp_frag"] = data.memory_fragmentation; 
    String json_output; 

    serializeJson(doc, json_output);

    return json_output; 
}


String generate_hs_telemetry_json_string(const high_speed_telemetry_data_t& data){ 

    JsonDocument doc; 

    doc["type"] = "hs_telemetry";   

    doc["esp_runtime"] = data.run_time; 
    doc["esp_min_loop"] = data.esp_min_loop_time;
    doc["esp_max_loop"] = data.esp_max_loop_time; 
    doc["esp_avg_loop"] = data.esp_avg_loop_time;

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