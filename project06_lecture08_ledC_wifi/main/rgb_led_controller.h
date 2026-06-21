/*
 * rgb_led_controller.h
 *
 *  Created on: Jan 18, 2026
 *      Author: zaeem ahmed
 */

#ifndef RGB_LED_CONTROLLER_H_
#define RGB_LED_CONTROLLER_H_

// Includes





// Macros and defines
#define RED_LED_GPIO_PIN   25
#define GREEN_LED_GPIO_PIN 26
#define BLUE_LED_GPIO_PIN  27

#define RGB_LED_CHANNEL_NUM 3






// Externed variables







// Typedefs
/**
 * This typedef is a struct that will store the info of an ledc channel
 * @note This is a typedef struct post fixed by _t
 */
typedef struct
{
	int channel;
	int gpio;
	int mode;
	int timer;
} ledc_info_t;

/**
 * Provide a description for your typedef
 * @note postfix enums with "_e".
 */








// Public function prototypes

/**
 * This function is called to set the led color to indicate the WIFI app started
 */
void rgb_led_controller_wifi_app_started(void);
/**
 * This function is called to set the led color to indicate the HTTP server started
 */
void rgb_led_controller_http_server_started(void);
/**
 * This function is called to set the led color to indicate the ESP32 has been connected
 * to an access point
 */
void rgb_led_controller_wifi_connected(void);
/**
 * This function is called to set the led color to indicate the ESP32 is UP, application started
 * and Led is working fine.
 */
void rgb_led_controller_normal_state(void);










#endif /* RGB_LED_CONTROLLER_H_ */