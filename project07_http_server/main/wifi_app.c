/*
 * wifi_app.c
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
#include "lwip/netdb.h"

// Include application headers:
#include "rgb_led_controller.h"
#include "wifi_app.h"
#include "tasks_common.h"
#include "http_server.h"

// Global objects
static const char* TAG = "WIFI_app";							// tag to be used while logging
static QueueHandle_t wifi_app_queue_handle;  					// handler for the main queue of events
esp_netif_t* esp_netif_sta = NULL;      						// netword interface object for AP
esp_netif_t* esp_netif_ap = NULL;       						// netword interface object for STA
uint8_t  wifi_connected =0;
esp_netif_t *wifi_net_interface_p = NULL;
//wifi_init_config_t wifi_init_cfg;
wifi_config_t wifi_configurations = {
	.sta.ssid = "zaeem",
	.sta.password = "123456789",
	.sta.scan_method = WIFI_ALL_CHANNEL_SCAN,
	.sta.bssid_set = 0,
	.sta.channel = 0, 											// no preferrences about the frequency channel
	.sta.sort_method = WIFI_CONNECT_AP_BY_SIGNAL,
	.sta.threshold.authmode = 0, 								//  the default threshold and the default RSSI threshold are -127 dBm.
	.ap.ssid = WIFI_AP_SSID,                         			/**< SSID of soft-AP. If ssid_len field is 0, this must be a Null terminated string. Otherwise, length is set according to ssid_len. */
    .ap.password = WIFI_AP_PASSWORD,                     		/**< Password of soft-AP. */
	.ap.ssid_len = strlen(WIFI_AP_SSID),
    .ap.channel = WIFI_AP_CHANNEL,            					// frequency channel between 1 and 11
    .ap.authmode = WIFI_AUTH_WPA2_PSK,                			/**< Auth mode of soft-AP. Do not support AUTH_WEP, AUTH_WAPI_PSK and AUTH_OWE in soft-AP mode. When the auth mode is set to WPA2_PSK, WPA2_WPA3_PSK or WPA3_PSK, the pairwise cipher will be overwritten with WIFI_CIPHER_TYPE_CCMP by default, unless explicitly set.  */
    .ap.ssid_hidden = WIFI_AP_HIDDEN_SSID,                      /**< Broadcast SSID or not, default 0, broadcast the SSID */
    .ap.max_connection = WIFI_AP_MAX_CONNECTIONS,               /**< Max number of stations allowed to connect in */
    .ap.beacon_interval =  WIFI_AP_BEACON_INTERVAL,             /**< Beacon interval which should be multiples of 100. Unit: TU(time unit, 1 TU = 1024 us). Range: 100 ~ 60000. Default value: 100 */
	//.ap.csa_count = 3,     					                /**< Channel Switch Announcement Count. Notify the station that the channel will switch after the csa_count beacon intervals. Default value: 3 */
    //.ap.dtim_period = 1,              						/**< Dtim period of soft-AP. Range: 1 ~ 10. Default value: 1 */
    //.ap.pairwise_cipher;       								/**< Pairwise cipher of SoftAP, group cipher will be derived using this. Cipher values are valid starting from WIFI_CIPHER_TYPE_TKIP, enum values before that will be considered as invalid and default cipher suites(TKIP+CCMP) will be used. Valid cipher suites in softAP mode are WIFI_CIPHER_TYPE_TKIP, WIFI_CIPHER_TYPE_CCMP, WIFI_CIPHER_TYPE_TKIP_CCMP, WIFI_CIPHER_TYPE_GCMP and WIFI_CIPHER_TYPE_GCMP256. */
    //.ap.ftm_responder;  				                     	/**< Enable FTM Responder mode */
    //.ap.pmf_cfg;                								/**< Configuration for Protected Management Frame */
    //.ap.sae_pwe_h2e;        									/**< Configuration for SAE PWE derivation method */
    //.ap.transition_disable: 1;            					/**< Whether to enable transition disable feature */
    //.ap.sae_ext: 1;                       					/**< Enable SAE EXT feature. SOC_GCMP_SUPPORT is required for this feature. */
    //.ap.wpa3_compatible_mode: 1;          					/**< Enable WPA3 compatible authmode feature. Note: Enabling this will override the AP configuration's authmode and pairwise_cipher. The AP will operate as a WPA2 access point for all stations except for those that support WPA3 compatible mode. Only WPA3 compatibility mode stations will be able to use WPA3-SAE */
    //.ap.reserved: 5;                      					/**< Reserved for future feature set */
    //.ap.bss_max_idle_cfg;  									/**< Configuration for bss max idle, effective if CONFIG_WIFI_BSS_MAX_IDLE_SUPPORT is enabled */
    //.ap.gtk_rekey_interval;              						/**< GTK rekeying interval in seconds. If set to 0, GTK rekeying is disabled. Range: 60 ~ 65535 including 0. */
};


// Private function prototypes
void wifi_events_handler(void *event_handler_arg, esp_event_base_t event_base, int32_t event_id, void *event_data);


/**
 * This function will be called when any wifi event is ouccered, this is the handler function 
 * @param args_data aside from the event data, this data passed by the handler register funtion
 * @param event_base base id of the event to which this handler function is registered
 * @param event_id sub id of the wifi events 
 * @param event_data event data 
 */
static void wifi_app_event_handler_wifi (void* args_data, esp_event_base_t event_base, int32_t event_id, void* event_data)
{
	if(event_base == WIFI_EVENT)
	{
		ESP_LOGI(TAG, "WIFI ***event*** ouccererd ");
		switch ( event_id )
		{
			case WIFI_EVENT_AP_START:
				ESP_LOGI(TAG, "Wifi ap has started");
				break;
			case WIFI_EVENT_AP_STOP:
				ESP_LOGI(TAG, "Wifi ap has stoped");
				break;
			case WIFI_EVENT_AP_STADISCONNECTED:
				ESP_LOGI(TAG, "Wifi ap sta device is disconnected");
				break;
			case WIFI_EVENT_AP_STACONNECTED:
				wifi_event_ap_staconnected_t *sta_mac = event_data;	
				ESP_LOGI(TAG, "Wifi ap sta device is connected, MAC : %d:%d:%d:%d:%d:%d",
				sta_mac->mac[0], sta_mac->mac[1], sta_mac->mac[2], sta_mac->mac[3], sta_mac->mac[4], sta_mac->mac[5]);
				ESP_LOGI(TAG, "starting the http server .....");
				http_app_start();
				break;
			case WIFI_EVENT_STA_START:
				ESP_LOGI(TAG, "Wifi sta has started");
				break;
			case WIFI_EVENT_STA_CONNECTED:
				wifi_event_sta_connected_t *ap_ssid = event_data;
				ESP_LOGI(TAG, "Wifi sta is connected to an AP ssid : %.*s", ap_ssid->ssid_len, ap_ssid->ssid);
				break;
			case WIFI_EVENT_STA_DISCONNECTED:
				ESP_LOGI(TAG, "Wifi sta is disconnected from an AP");
				break;
			default:
				break; 
		}
	}
}

/**
 * This function will be called when any IP event is ouccered, this is the handler function 
 * @param args_data aside from the event data, this data passed by the handler register funtion
 * @param event_base base id of the event to which this handler function is registered
 * @param event_id sub id of the IP events 
 * @param event_data event data 
 */
static void wifi_app_event_handler_ip (void* args_data, esp_event_base_t event_base, int32_t event_id, void* event_data)
{
	if( event_base == IP_EVENT)
	{
		ESP_LOGI(TAG, "IP ***event*** ouccererd ");
		switch( event_id )
		{
			case IP_EVENT_ASSIGNED_IP_TO_CLIENT:
				ip_event_assigned_ip_to_client_t *ip_assigned_1 = event_data;
				uint8_t ip_array_1[4] = { (uint8_t)(0xFF & (ip_assigned_1->ip.addr)>>24) , 
										(uint8_t)(0xFF & (ip_assigned_1->ip.addr)>>16) ,
										(uint8_t)(0xFF & (ip_assigned_1->ip.addr)>>8)  ,
										(uint8_t)(0xFF & (ip_assigned_1->ip.addr)) };
				ESP_LOGI(TAG, "The ap has assigned an ip : %d.%d.%d.%d to the device", 
					ip_array_1[3], ip_array_1[2], ip_array_1[1], ip_array_1[0]);
				break;
			case IP_EVENT_STA_GOT_IP:
				esp_netif_ip_info_t *ip_assigned_2 = event_data;
				uint8_t ip_array_2[4] = {	(uint8_t)(0xFF & ip_assigned_2->ip.addr>>24) , 
										(uint8_t)(0xFF & ip_assigned_2->ip.addr>>16) ,
										(uint8_t)(0xFF & ip_assigned_2->ip.addr>>8)  ,
										(uint8_t)(0xFF & ip_assigned_2->ip.addr) };
				ESP_LOGI(TAG, "The esp32 station has got an IP : %d.%d.%d.%d ", 
					ip_array_2[3], ip_array_2[2], ip_array_2[1], ip_array_2[0]);
				break;
			default:
				break;
		}
	}
}

/**
 * Initializes the wifi application event handler for the wifi and IP events
 */
static void wifi_app_event_handler_init(void)
{
	ESP_ERROR_CHECK( esp_event_loop_create_default());
	esp_event_handler_instance_t wifi_event_handler_inst;
	esp_event_handler_instance_t ip_event_handler_inst;
	esp_event_handler_instance_register(WIFI_EVENT, ESP_EVENT_ANY_ID, wifi_app_event_handler_wifi, NULL, &wifi_event_handler_inst);
	esp_event_handler_instance_register(IP_EVENT, ESP_EVENT_ANY_ID, wifi_app_event_handler_ip, NULL, &ip_event_handler_inst);
}


/**
 * This function initializes the TCP and wifi in default configurations
 */
static void wifi_app_wifi_init(void)
{
	// initializing the nertwork interface
	ESP_ERROR_CHECK(esp_netif_init());

	// setting the wifi data storage device
	wifi_init_config_t wifi_init_config = WIFI_INIT_CONFIG_DEFAULT();
	ESP_ERROR_CHECK(esp_wifi_init(&wifi_init_config));
	ESP_ERROR_CHECK(esp_wifi_set_storage(WIFI_STORAGE_RAM));

	// creating the defalult network interfaces of the wifi AP and STA
	esp_netif_ap = esp_netif_create_default_wifi_ap();
	esp_netif_sta = esp_netif_create_default_wifi_sta();

}


/**
 * Configures the wifi access point settings and assigns the static IP to soft AP
 */
static void wifi_app_soft_ap_config(void)
{
	esp_netif_ip_info_t wifi_app_soft_ap_ip_info;
	memset(&wifi_app_soft_ap_ip_info,0x00,sizeof(esp_netif_ip_info_t));

	// stopping the dhcp services for the ap interface, must call this first and cannot be changed during the runtime
	ESP_ERROR_CHECK( esp_netif_dhcps_stop(esp_netif_ap));

	// configuring the static ip, subnet and gateway
	if ( ! inet_pton(AF_INET, WIFI_AP_IP, &wifi_app_soft_ap_ip_info.ip ))
	{
		// conversion failed
		ESP_LOGE(TAG, "p to n conversion failed");
	}
	if ( ! inet_pton(AF_INET, WIFI_AP_DEFAULT_GATEWAY, &wifi_app_soft_ap_ip_info.gw ))
	{
		// conversion failed
		ESP_LOGE(TAG, "p to n conversion failed");
	}
	if ( ! inet_pton(AF_INET, WIFI_AP_SUBNET_MASK, &wifi_app_soft_ap_ip_info.netmask ))
	{
		// conversion failed
		ESP_LOGE(TAG, "p to n conversion failed");
	}
	ESP_ERROR_CHECK( esp_netif_set_ip_info(esp_netif_ap, &wifi_app_soft_ap_ip_info));

	// starting the dhcp server back
	ESP_LOGI(TAG, "starting the dhcp server back");
	ESP_ERROR_CHECK( esp_netif_dhcps_start(esp_netif_ap));

	// setting the wifi operating mode to station and ap 
	ESP_ERROR_CHECK( esp_wifi_set_mode(WIFI_MODE_APSTA));

	// setting the user defined configurations of the wifi like ssid and password for both ap and sta interfaces
	ESP_ERROR_CHECK( esp_wifi_set_config(WIFI_IF_AP, &wifi_configurations));
	ESP_ERROR_CHECK( esp_wifi_set_config(WIFI_IF_STA, &wifi_configurations));
	ESP_ERROR_CHECK( esp_wifi_set_bandwidth(WIFI_IF_AP, WIFI_AP_BANDWIDTH) );
	ESP_ERROR_CHECK( esp_wifi_set_ps(WIFI_STA_PWR_SAVEING_MODE));
	//ESP_ERROR_CHECK( esp_wifi_start());
}


/**
 * This is the actual thread of wifi that runs in a continueus loop.
 * @param params void pointer passed when creating this task
 * @return void
 */
//typedef void (* TaskFunction_t)( void * );
static void app_wifi_task( void* params )
{
	wifi_app_queue_message_t msg;

	// Initializing the event handler
	wifi_app_event_handler_init();

	// Initializing the wifi and network interface
	wifi_app_wifi_init();

	// Configure the soft AP
	wifi_app_soft_ap_config();

	// Starting the wifi
	if( esp_wifi_start() != ESP_OK)
	{
		ESP_LOGE(TAG, " wifi was unable to start");
	}

	// Send first event message
	wifi_app_send_message(WIFI_APP_MSG_START_HTTP_SERVER);
	
	/********************* infinite loop *********************/
	while(1)
	{
		xQueueReceive(wifi_app_queue_handle, &msg, portMAX_DELAY);
		switch(msg.msg_id)
		{
			case WIFI_APP_MSG_START_HTTP_SERVER:
				ESP_LOGI(TAG, "Starting the http server");
				//start_http_server();
				rgb_led_controller_http_server_started();
				break;
			case WIFI_APP_MSG_CONNECTING_FROM_HTTP_SERVER:
				ESP_LOGI(TAG, "connecting from the http server");
				break;
			case WIFI_APP_MSG_STA_CONNECTED_GOT_IP:
				ESP_LOGI(TAG, "wifi in station mode got an IP");
				rgb_led_controller_wifi_connected();
				break;
			default:
				break;
		}
	}
}




void start_wifi_task(void)
{
	ESP_LOGI(TAG, "Starting the wifi task !");

	// changing the led status
	rgb_led_controller_wifi_app_started();

	// changing the log level to esp log none
	esp_log_level_set("wifi", ESP_LOG_NONE);

	// creating the queue for the messages
	wifi_app_queue_handle = xQueueCreate(3, sizeof(wifi_app_queue_message_t));
	
	// creating the task 
	if( xTaskCreatePinnedToCore(app_wifi_task, "wifi_task", 
		WIFI_APP_TASK_STACK_SIZE, NULL, WIFI_APP_TASK_PRIORITY, NULL, 
		WIFI_APP_TASK_CORE_ID) == pdPASS)
	{
		//creation of the task successful
		ESP_LOGI(TAG, "WIFI task is created successfully");
	}
	else
	{
		ESP_LOGE(TAG, "WIFI task is NOT created successfully");
	}
    
}


BaseType_t wifi_app_send_message(wifi_app_messages_e msg_id)
{
	wifi_app_queue_message_t msg;
	msg.msg_id = msg_id;
	return xQueueSend(wifi_app_queue_handle, &msg, portMAX_DELAY);
}







