/*
 * wifi_app.h
 *
 *  Created on: April 18, 2026
 *      Author: zaeem ahmed
 */

#ifndef WIFI_APP_H_
#define WIFI_APP_H_

// Includes
#include "esp_netif.h"

// Macros and defines
#define WIFI_AP_SSID "ZAEEM ESPRESSIVE"         // SSID of the access point
#define WIFI_AP_PASSWORD "0123456789"           // password of the access point
#define WIFI_AP_CHANNEL 4                       // channel (2.4 Ghz band) of the access point
#define WIFI_AP_BEACON_INTERVAL 200             // beacon interval of the access point
#define WIFI_AP_MAX_CONNECTIONS 5               // access point maximum stations
#define WIFI_AP_HIDDEN_SSID 0                   // access point ssid is not hidden
#define WIFI_AP_BANDWIDTH WIFI_BW_HT20          // access point bandwidth is 20Mhz, can also be 40
#define WIFI_AP_IP "192.168.0.1"                // ip of the access point
#define WIFI_AP_DEFAULT_GATEWAY "192.168.0.1"   // default gateway of the access point
#define WIFI_AP_SUBNET_MASK "255.255.255.0"     // subnet mask for the access point private network

#define WIFI_STA_PWR_SAVEING_MODE WIFI_PS_NONE  // power saving mode is not used

#define WIFI_MAX_RETRIES 5                      // max number of retries on disconnecting
#define WIFI_MAX_SSID_LED 32                    // max number of characters in ssid
#define WIFI_MAX_PASSWORD_LEN 64                // max number of characters in password

// Externed variables
extern esp_netif_t* esp_netif_sta;      // netword interface object for AP
extern esp_netif_t* esp_netif_ap;       // netword interface object for STA

// Typedefs
/**
 * Message IDs for the wifi application task
 * @note postfix enums with "_e".
 */
typedef enum wifi_app_messages
{
	WIFI_APP_MSG_START_HTTP_SERVER = 0,
	WIFI_APP_MSG_CONNECTING_FROM_HTTP_SERVER,
	WIFI_APP_MSG_STA_CONNECTED_GOT_IP,
} wifi_app_messages_e;

/**
 * This typedef is used to send messages to the queue of the wifi application.
 * @note postfix structs with "_t".
 */
typedef struct wifi_app_queue_message
{
	wifi_app_messages_e msg_id;
}  wifi_app_queue_message_t;

// Public function prototypes
/**
 * This function is used to send the messages to wifi application.
 * @param msg_id from this wifi_app_messages_e enum
 * @return pdTRUE if an item was successfully sent to the queue, and pdFALSE if not.
 */
BaseType_t wifi_app_send_messagae(wifi_app_messages_e msg_id);

/**
 * This function is called from the main app to initialize and start he wifi task.
 * This function indeed initializes and starts the wifi. 
 */
void start_wifi_task(void);

#endif /* WIFI_APP_H_ */













