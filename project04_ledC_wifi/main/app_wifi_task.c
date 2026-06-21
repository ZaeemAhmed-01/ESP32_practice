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
	.sta.threshold.authmode = 0 //  the default threshold and the default RSSI threshold are -127 dBm.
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

	// initializing the event loop and register the wifi events callback function
	if( esp_event_loop_create_default() != ESP_OK)
		ESP_LOGE(TAG, "Wifi event loop is not initlialized");

	if ( esp_event_handler_register(
		ESP_EVENT_ANY_BASE , ESP_EVENT_ANY_ID , 
		wifi_events_handler, NULL) != ESP_OK)
		ESP_LOGE(TAG, "Wifi event callback function is not Registered");

	// create default network interface instance binding station with TCP/IP stack.
	wifi_net_interface_p = esp_netif_create_default_wifi_sta();
	if( wifi_net_interface_p == NULL)
		ESP_LOGE(TAG, "wifi network interface not is created");

	// initializing the wifi task
	wifi_init_config_t wifi_init_cfg = WIFI_INIT_CONFIG_DEFAULT();
	if( esp_wifi_init(&wifi_init_cfg) != ESP_OK)
		ESP_LOGE(TAG, "wifi task is not initialized");
	
	/******************* wifi configuration ******************/
	// setting the wifi mode to station mode
	if( esp_wifi_set_mode(WIFI_MODE_STA) != ESP_OK)
		ESP_LOGE(TAG, "wifi mode is not set to station");

	// setting the general configuration of wifi in station mode
	if( esp_wifi_set_config(WIFI_IF_STA, &wifi_configurations) != ESP_OK)
		ESP_LOGE(TAG, "wifi configuration are failed to set");
	
	/******************** start and connect the wifi *********************/
	// starting the wifi
	if( esp_wifi_start() != ESP_OK)
	{
		ESP_LOGE(TAG, "wifi failed to start");
	}else
	{
		ESP_LOGI(TAG, "Wifi is started successfully");
	}

	/********************* infinite loop *********************/
	while(1)
	{
		
		// making the wifi to connect to specified AP
		if( esp_wifi_connect() == ESP_OK && wifi_connected)
		{
			ESP_LOGI(TAG, "WIFI is finding for the APs");
			vTaskDelay(pdMS_TO_TICKS(100000));
		}else
		{
			ESP_LOGE(TAG, "wifi failed to connect");
		}
		vTaskDelay(pdMS_TO_TICKS(1000));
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

    if(event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_START)
    {
        ESP_LOGI(TAG, "WiFi started, connecting...");
        esp_wifi_connect();
    }

    if(event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_CONNECTED)
    {
        rgb_led_controller_wifi_connected();
        ESP_LOGI(TAG, "Wifi connected in station mode");
    }

    if(event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP)
    {
        ESP_LOGI(TAG, "Wifi station mode got IP");
    }
}



// Public functions go below the private/static functions
// Note: a description of public funcitons is not necessary
// as it is already included in the header file.
void start_wifi_task(void)
{
	if( xTaskCreate(
    	app_wifi_task, "wifi_task", 4*1024, NULL, 6, NULL) == pdPASS)
	{
		//creation of the task successful
		ESP_LOGI(TAG, "WIFI task is created successfully");
	}
	else
	{
		ESP_LOGE(TAG, "WIFI task is NOT created successfully");
	}
    
}











