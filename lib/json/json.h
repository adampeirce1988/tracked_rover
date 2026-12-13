#ifndef JSON_H
#define JSON_H


#include <telemetry.h>
#include <ArduinoJson.h>

#include "telemetry_types.h"

// legaacy JSON packet builder
String generate_ls_telemetry_json_string(const low_speed_telemetry_data_t& data);  // generates and returns a JSON string
String generate_hs_telemetry_json_string(const high_speed_telemetry_data_t& data);  // generates and returns a JSON string

// build short-ID packets
bool build_low_speed_packet( const low_speed_telemetry_data_t& data, char* buffer, size_t capacity);
bool build_high_speed_packet( const high_speed_telemetry_data_t& data, char* buffer, size_t capacity);

// Packet test
void test_packet_writer(); 
void test_telemetry_packet_builders();

#endif