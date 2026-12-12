
#ifndef SERVER_H
#define SERVER_H

#include <Arduino.h>

//=============================================================================*
// Server API Interface
//=============================================================================*

void server_init();
void server_run();

// WebSocket interface
void web_socket_broadcast_text(const char* message);

uint8_t websocket_connected_client_count();
uint32_t websocket_dropped_packet_count();

#endif
