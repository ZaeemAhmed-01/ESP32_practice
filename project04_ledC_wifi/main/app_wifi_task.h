/*
 * app_wifi_controller.h
 *
 *  Created on: March 07, 2026
 *      Author: zaeem ahmed
 */

#ifndef APP_WIFI_CONTROLLER_H_
#define APP_WIFI_CONTROLLER_H_

// Includes
#include "rgb_led_controller.h"

// Macros and defines
// #define CODING_STYLE_EXAMPLE_DEFINE	"Coding Style"		// Describe it if necessary

// Externed variables
// extern esp_netif_t* coding_style_esp_netif_sta;
// extern esp_netif_t* coding_style_esp_netif_ap;

// Typedefs
/**
 * Provide a description for your typedef
 * @note Add notes if necessary.
 * @note postfix enums with "_e".
 */
// typedef enum
// {
// 	CODING_STYLE_FIRST = 0,
// 	CODING_STYLE_SECOND,
// 	CODING_STYLE_THIRD,
// } coding_style_message_e;

/**
 * Provide a description for your typedef
 * @note postfix structs with "_t".
 */
// typedef struct
// {
// 	coding_style_message_e msgID;
// 	void *param;
// } coding_style_queue_message_t;

// Public function prototypes
/**
 * This function is called from the main app to initialize and start he wifi task.
 */
void start_wifi_task(void);

#endif /* APP_WIFI_CONTROLLER_H_ */













