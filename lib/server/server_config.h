#ifndef SERVER_CONFIG_H
#define SERVER_CONFIG_H

#include <stdint.h>
#include <stddef.h>


//=============================================================================*
// Websocket Configuration (CONFIG) 
//=============================================================================*

constexpr uint16_t web_socket_port_number    = 81;      // Defines the port no of the web socket server
constexpr size_t max_message_size            = 256;     // Maximum permitted size, in bytes, of an incoming WebSocket message.
constexpr uint8_t max_connected_clients      = 2;       // Maximum number of simultaneous client connections accepted by the server.


// web socket ring buffer
constexpr size_t max_telemetry_packet_size   = 512;     // Maximum size, in bytes, of an outgoing telemetry packet stored in the broadcast queue.(Includes space for the null terminator.)
constexpr uint8_t broadcast_queue_capacity   = 4;       // Maximum number of telemetry packets that can be held in the broadcast queue simultaneously.
constexpr uint8_t max_queue_attempts         = 5;       // Maximum number of attempts made to add a telemetry packet to the broadcast queue.  


#endif