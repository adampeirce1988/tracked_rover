

#include <Arduino.h>
#include <ArduinoJson.h>
#include "telemetry_types.h"
#include "packet_writer.h"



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

bool build_low_speed_packet( const low_speed_telemetry_data_t& data, char* buffer, size_t capacity){

    PacketWriter packet(buffer, capacity); 

    packet.begin("ls_telemetry");
    
    // vehicle state
    packet.add_u("A02", data.vehicle_state_id);

    // Battery 
    packet.add_f("B01", data.battery_voltage, 2); 

    // WiFi
    packet.add_i("C01", data.wifi_signal);
    packet.add_u("C03", data.wifi_mode_id);
    packet.add_u("C04", data.connected_clients); 

    // ESP32  
    packet.add_u("D05", data.cpu_frequency);
    packet.add_f("D06", data.cpu_temperature, 1);
    packet.add_u("D07", data.free_heap);
    packet.add_u("D08", data.min_free_heap); 
    packet.add_u("D09", data.largest_free_mem_block);
    packet.add_u("D10", data.memory_fragmentation); 

    packet.end(); 

    if(!packet.ok()){

        if(buffer != nullptr && capacity > 0){
            buffer[0] ='\0';
        }
        return false;
    }

    return true; 
} 

bool build_high_speed_packet(const high_speed_telemetry_data_t& data, char* buffer, size_t capacity) {

    PacketWriter packet(buffer, capacity);

    packet.begin("hs_telemetry");

    // ESP32
    packet.add_f("D01", data.run_time, 1);
    packet.add_u("D02", data.esp_min_loop_time);
    packet.add_u("D03", data.esp_max_loop_time);
    packet.add_u("D04", data.esp_avg_loop_time);

    // MPU6050
    packet.add_f("F01", data.acc_x, 2);
    packet.add_f("F02", data.acc_y, 2);
    packet.add_f("F03", data.acc_z, 2);

    packet.add_f("F04", data.gyro_x, 1);
    packet.add_f("F05", data.gyro_y, 1);
    packet.add_f("F06", data.gyro_z, 1);

    packet.end();

    if(!packet.ok()){

        if(buffer != nullptr && capacity > 0){
            buffer[0] = '\0'; 
        }
        return false; 
    }
    return true; 
}



void test_packet_writer(){ 

    char buffer[128]; 

    PacketWriter packet(buffer, sizeof(buffer));

    packet.begin("test");
    packet.add_u("A01", 42);
    packet.add_i("A02", -12);
    packet.add_f("B01", 12.34f, 2);
    packet.end();

    if(packet.ok()){
        Serial.println(buffer); 
    }
    else{
        Serial.println("packer overflowed"); 
    }
}

void test_telemetry_packet_builders() {

    // Test buffer
    char ls_buffer[512];
    char hs_buffer[512];

    // Low-speed test data
    low_speed_telemetry_data_t ls_data;

    ls_data.vehicle_state_id = 3;
    ls_data.battery_voltage = 12.6f;
    ls_data.wifi_signal = -56;
    ls_data.wifi_mode_id = 1;
    ls_data.connected_clients = 2;
    ls_data.cpu_frequency = 240;
    ls_data.cpu_temperature = 48.3f;
    ls_data.free_heap = 150000;
    ls_data.min_free_heap = 120000;
    ls_data.largest_free_mem_block = 80000;
    ls_data.memory_fragmentation = 12;

    // High-speed test data
    high_speed_telemetry_data_t hs_data;

    hs_data.run_time = 123.4f;
    hs_data.esp_min_loop_time = 100;
    hs_data.esp_max_loop_time = 2500;
    hs_data.esp_avg_loop_time = 420;

    hs_data.acc_x = 0.12f;
    hs_data.acc_y = -0.48f;
    hs_data.acc_z = 9.72f;

    hs_data.gyro_x = 12.5f;
    hs_data.gyro_y = -8.3f;
    hs_data.gyro_z = 32.7f;

    // Build and print low-speed packet
    if (build_low_speed_packet(ls_data, ls_buffer, sizeof(ls_buffer))) {
        Serial.printf("LS packet (%u bytes): %s\n",
                      (unsigned)strlen(ls_buffer), ls_buffer);
    }
    else {
        Serial.println("LS packet build failed!");
    }

    // Build and print high-speed packet
    if (build_high_speed_packet(hs_data, hs_buffer, sizeof(hs_buffer))) {
        Serial.printf("HS packet (%u bytes): %s\n",
                      (unsigned)strlen(hs_buffer), hs_buffer);
    }
    else {
        Serial.println("HS packet build failed!");
    }
}