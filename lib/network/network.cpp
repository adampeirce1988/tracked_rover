
#include <WiFi.h>
#include <Arduino.h>
#include <LittleFS.h>
#include <WebServer.h>
#include "debug.h"
#include "update.h"
#include "credentials.h"
#include "network_types.h"
  


/*=============================================================================*
 * Debug Configuration
*=============================================================================*/

#define DEBUG_FILE DBG_WIFI 


/*=============================================================================*
 * WIFI configuration 
*=============================================================================*/

constexpr uint8_t max_connection_attemps = 10;   // max connection atempts 
WIFI_STATUS wifi_status = WIFI_STATUS::FAILED;


/*-------------------------------------------------------------------------*  
  * Setup wifi 
*-------------------------------------------------------------------------*/
WIFI_STATUS wifi_init(){

    wifi_status = WIFI_STATUS::FAILED; 
    uint8_t connection_attemps  = 0;
    bool AP_mode_status         = false; 

    // connecting to prconfigured wifi 
    DEBUG_PORT.println("WiFi initlising . . ."); 
    DEBUG_PORT.print("Attempting to connect to: "); 
    DEBUG_PORT.println(WIFI_SSID);
    DEBUG_PORT.print("Connecting:"); 

    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD); 

    while(WiFi.status() != WL_CONNECTED  && connection_attemps < max_connection_attemps){

        // print for visual progress
        DEBUG_PORT.print(" .");
        connection_attemps ++;
        delay(500); 
    }

    if(WiFi.status() == WL_CONNECTED){
        // print connection details
        DEBUG_PORT.print("connectio to: ");
        DEBUG_PORT.println(WIFI_SSID);
        DEBUG_PORT.print("IP address: ");
        DEBUG_PORT.println(WiFi.localIP());

        wifi_status = WIFI_STATUS::STA_MODE; 

    }
    else{ 

        DEBUG_PRINT_MSG_VAL(DEBUG_FILE, DEBUG_ERROR, "WIFI", "Failed to connecto to: ", WIFI_SSID);

        DEBUG_PORT.print("Switching to access point mode!"); 

        WiFi.mode(WIFI_AP); 
        AP_mode_status = WiFi.softAP(WIFI_SSID_AP_MODE);
        
        if(AP_mode_status){

            // connection sucsessful print details
            DEBUG_PORT.println("WiFi Netwok started!");
            DEBUG_PORT.print("Connected to: ");
            DEBUG_PORT.println(WIFI_SSID_AP_MODE);
            DEBUG_PORT.print("ESP32 IP address: ");
            DEBUG_PORT.println(WiFi.softAPIP());

            wifi_status = WIFI_STATUS::AP_MODE;
        }
        else{
            // repoert and connection error 
            DEBUG_PRINT_MSG_VAL(DEBUG_FILE, DEBUG_ERROR, "WIFI", "Failed to connecto to: ", WIFI_SSID_AP_MODE);
        }
    }

    return wifi_status; 
}


/*-------------------------------------------------------------------------*  
  * Wifi signal strength
*-------------------------------------------------------------------------*/
int8_t wifi_signal_strength(){

    return WiFi.RSSI(); // return the current connection strenght
}

/*-------------------------------------------------------------------------*  
  * Wifi Connection Cype
*-------------------------------------------------------------------------*/

// return the current mode as a string
const char* wifi_current_mode(){

   wifi_mode_t current_wifi_mode = WiFi.getMode(); 

   if(current_wifi_mode == WIFI_MODE_AP){
    return "AP";
   }
   else if(current_wifi_mode == WIFI_MODE_STA){
    return "STA"; 
   }
   else{
    return "---"; 
   }

}

// return the current mode as a uint8_t
const uint8_t wifi_current_mode_id(){
    return static_cast<uint8_t>(wifi_status);
}

