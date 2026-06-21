/*
 * app_wifi_controller.c
 *
 * Created on: March 07, 2026
 *      Author: zaeem ahmed
 */

// Include standard library header files e.g.:
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

// Include ESP-IDF headers:
#include "freertos/FreeRTOS.h"   // ← add this as the very first ESP-IDF include
#include "freertos/task.h"
#include "freertos/event_groups.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "esp_wifi.h"
#include "app_wifi_task.h"

// Include application headers:
//#include "coding_style.h"

// Global objects
static const char* TAG = "WIFI task";	// tag to be used while logging
uint8_t  wifi_connected =0;
esp_netif_t *wifi_net_interface_p = NULL;
//wifi_init_config_t wifi_init_cfg;
wifi_config_t wifi_configurations = {
	.sta.ssid = "zaeem",
	.sta.password = "123456789",
	.sta.scan_method = WIFI_ALL_CHANNEL_SCAN,
	.sta.bssid_set = 0,
	.sta.channel = 0, // no preferrences about the frequency channel
	.sta.sort_method = WIFI_CONNECT_AP_BY_SIGNAL,
	.sta.threshold.authmode = 0, //  the default threshold and the default RSSI threshold are -127 dBm.
	.ap.ssid = "Jimi Zefender",                         /**< SSID of soft-AP. If ssid_len field is 0, this must be a Null terminated string. Otherwise, length is set according to ssid_len. */
    .ap.password = "0123456789",                     /**< Password of soft-AP. */
	.ap.ssid_len = 13,
    .ap.channel = 1,            // frequency channel between 1 and 11
    .ap.authmode = WIFI_AUTH_WPA2_WPA3_PSK,                /**< Auth mode of soft-AP. Do not support AUTH_WEP, AUTH_WAPI_PSK and AUTH_OWE in soft-AP mode. When the auth mode is set to WPA2_PSK, WPA2_WPA3_PSK or WPA3_PSK, the pairwise cipher will be overwritten with WIFI_CIPHER_TYPE_CCMP by default, unless explicitly set.  */
    .ap.ssid_hidden = 0,                      /**< Broadcast SSID or not, default 0, broadcast the SSID */
    .ap.max_connection = 2,                   /**< Max number of stations allowed to connect in */
    .ap.beacon_interval =  100,                /**< Beacon interval which should be multiples of 100. Unit: TU(time unit, 1 TU = 1024 us). Range: 100 ~ 60000. Default value: 100 */
    .ap.csa_count = 3,                        /**< Channel Switch Announcement Count. Notify the station that the channel will switch after the csa_count beacon intervals. Default value: 3 */
    .ap.dtim_period = 1,                      /**< Dtim period of soft-AP. Range: 1 ~ 10. Default value: 1 */
    //.ap.pairwise_cipher;       /**< Pairwise cipher of SoftAP, group cipher will be derived using this. Cipher values are valid starting from WIFI_CIPHER_TYPE_TKIP, enum values before that will be considered as invalid and default cipher suites(TKIP+CCMP) will be used. Valid cipher suites in softAP mode are WIFI_CIPHER_TYPE_TKIP, WIFI_CIPHER_TYPE_CCMP, WIFI_CIPHER_TYPE_TKIP_CCMP, WIFI_CIPHER_TYPE_GCMP and WIFI_CIPHER_TYPE_GCMP256. */
    //.ap.ftm_responder;                       /**< Enable FTM Responder mode */
    //.ap.pmf_cfg;                /**< Configuration for Protected Management Frame */
    //.ap.sae_pwe_h2e;        /**< Configuration for SAE PWE derivation method */
    //.ap.transition_disable: 1;            /**< Whether to enable transition disable feature */
    //.ap.sae_ext: 1;                       /**< Enable SAE EXT feature. SOC_GCMP_SUPPORT is required for this feature. */
    //.ap.wpa3_compatible_mode: 1;          /**< Enable WPA3 compatible authmode feature. Note: Enabling this will override the AP configuration's authmode and pairwise_cipher. The AP will operate as a WPA2 access point for all stations except for those that support WPA3 compatible mode. Only WPA3 compatibility mode stations will be able to use WPA3-SAE */
    //.ap.reserved: 5;                      /**< Reserved for future feature set */
    //.ap.bss_max_idle_cfg;  /**< Configuration for bss max idle, effective if CONFIG_WIFI_BSS_MAX_IDLE_SUPPORT is enabled */
    //.ap.gtk_rekey_interval;              /**< GTK rekeying interval in seconds. If set to 0, GTK rekeying is disabled. Range: 60 ~ 65535 including 0. */

};


// Private function prototypes
void wifi_events_handler(void *event_handler_arg, esp_event_base_t event_base, int32_t event_id, void *event_data);


/**
 * This is the actual thread of wifi that runs in a continueus loop.
 * @param params void pointer passed when creating this task
 * @return void
 */
//typedef void (* TaskFunction_t)( void * );
static void app_wifi_task( void* params )
{

	// all the steps below are followed from the esp idf documeantion link below
	// https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-guides/wifi.html#esp32-wi-fi-station-general-scenario

	/**************** one time initialization ****************/ 
	// initializing the lightweight TCP/IP stack
	if( esp_netif_init() != ESP_OK)
		ESP_LOGE(TAG, "Lightweight TCP/IP stack is not initlialized");
	else 
		ESP_LOGE(TAG, "Lightweight TCP/IP stack is initlialized successfully");
		
	// initializing the event loop and register the wifi events callback function
	if( esp_event_loop_create_default() != ESP_OK)
		ESP_LOGE(TAG, "Wifi event loop is not initlialized");
	else
		ESP_LOGE(TAG, "Wifi event loop is initlialized successfully"); 


	if ( esp_event_handler_register(
		ESP_EVENT_ANY_BASE , ESP_EVENT_ANY_ID , 
		wifi_events_handler, NULL) != ESP_OK)
		ESP_LOGE(TAG, "Wifi event callback function is not Registered");
	else 
		ESP_LOGE(TAG, "Wifi generalized event callback function is Registered successfully");
		

	// create default network interface instance binding station with TCP/IP stack.
	wifi_net_interface_p = esp_netif_create_default_wifi_ap();
	if( wifi_net_interface_p == NULL)
		ESP_LOGE(TAG, "wifi network interface not is created");
	else
		ESP_LOGE(TAG, "wifi network interface in AP modes is created successfully");

	// initializing the wifi internal task
	wifi_init_config_t wifi_init_cfg = WIFI_INIT_CONFIG_DEFAULT();
	if( esp_wifi_init(&wifi_init_cfg) != ESP_OK)
		ESP_LOGE(TAG, "wifi internal task is not initialized");
	else 
		ESP_LOGE(TAG, "wifi internal task is initialized successfully");
	
	/******************* wifi configuration ******************/
	// setting the wifi mode to station mode
	if( esp_wifi_set_mode(WIFI_MODE_AP) != ESP_OK)
		ESP_LOGE(TAG, "wifi mode is not set to station");
	else 
		ESP_LOGE(TAG, "wifi mode is successfully set to the AP mode");

	// setting the general configuration of wifi in AP mode
	if( esp_wifi_set_config(WIFI_IF_AP, &wifi_configurations) != ESP_OK)
		ESP_LOGE(TAG, "wifi configuration are failed to set");
	else 
		ESP_LOGE(TAG, "wifi configuration are done successfully");
	
	/******************** start and connect the wifi *********************/
	// starting the wifi
	if( esp_wifi_start() != ESP_OK)
	{
		ESP_LOGE(TAG, "wifi failed to start");
	}else
	{
		ESP_LOGI(TAG, "Wifi is started successfully");
	}

	//setting the application state to normal
	rgb_led_controller_normal_state();
	/********************* infinite loop *********************/
	while(1)
	{
		vTaskDelay(1000);
	}
}

	
/**
 * This function is called by the event loop library when the specified event occurs.
 * This is the function registered to the event base : WIFI_EVENT for all the event IDs.
 * @param params void pointer passed when creating this task
 * @return void
 */
//typedef void (*esp_event_handler_t)(void *event_handler_arg, esp_event_base_t event_base, int32_t event_id, void *event_data)
void wifi_events_handler(void *event_handler_arg, esp_event_base_t event_base, int32_t event_id, void *event_data)
{
    ESP_LOGI(TAG, " _____--------------Wifi event handler called --------------_____");
/*
	if(event_base == WIFI_EVENT && event_id == WIFI_EVENT_AP_STACONNECTED)
    {
        ESP_LOGI(TAG, "Wifi AP is connected to a station");
		rgb_led_controller_wifi_connected();
    }
*/
	if (event_base == IP_EVENT && event_id == IP_EVENT_AP_STAIPASSIGNED) 
	{
		ip_event_ap_staipassigned_t* event = (ip_event_ap_staipassigned_t*) event_data;
		ESP_LOGI("WIFI_AP", "Station connected! IP: " IPSTR, IP2STR(&event->ip));
		rgb_led_controller_wifi_app_started();
	}
/*
	if (event_base == IP_EVENT && event_id == IP_EVENT_ASSIGNED_IP_TO_CLIENT) 
	{
		ip_event_ap_staipassigned_t* event = (ip_event_ap_staipassigned_t*) event_data;
		ESP_LOGI("WIFI_AP", "Station connected! IP: " IPSTR, IP2STR(&event->ip));
		rgb_led_controller_wifi_app_started();
	}
*/
}



// Public functions go below the private/static functions
// Note: a description of public funcitons is not necessary
// as it is already included in the header file.
void start_wifi_task(void)
{
	if( xTaskCreate(
    	app_wifi_task, "wifi_task", 8*1024, NULL, 6, NULL) == pdPASS)
	{
		//creation of the task successful
		ESP_LOGI(TAG, "WIFI task is created successfully");
	}
	else
	{
		ESP_LOGE(TAG, "WIFI task is NOT created successfully");
	}
    
}











