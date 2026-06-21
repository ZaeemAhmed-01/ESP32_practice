/*
 * rgb_led_controller.c
 *
 *  Created on: Jan 18, 2026
 *      Author: zaeem ahmed
 */

// Standard library header files 
#include <stdbool.h>
#include <stdio.h>
// Include ESP-IDF headers:
#include "driver/ledc.h"

// Include application headers:
#include "rgb_led_controller.h"


// Global variables
ledc_info_t rgb_led_ch[RGB_LED_CHANNEL_NUM];
bool led_channels_initialized = false;












/**
 * This function initializes each RGB led channel, including the gpio,
 * mode and timer.
 * @return TRUE, if successful
 */
static bool rgb_led_controller_channel_init(void)
{
	// ledc channel for RED
	rgb_led_ch[0].channel = LEDC_CHANNEL_0;
	rgb_led_ch[0].gpio = RED_LED_GPIO_PIN;
	rgb_led_ch[0].mode = LEDC_HIGH_SPEED_MODE;
	rgb_led_ch[0].timer = LEDC_TIMER_0;

	// ledc channel for GREEN
	rgb_led_ch[1].channel = LEDC_CHANNEL_1;
	rgb_led_ch[1].gpio = GREEN_LED_GPIO_PIN;
	rgb_led_ch[1].mode = LEDC_HIGH_SPEED_MODE;
	rgb_led_ch[1].timer = LEDC_TIMER_0;

	// ledc channel for BLUE
	rgb_led_ch[2].channel = LEDC_CHANNEL_2;
	rgb_led_ch[2].gpio = BLUE_LED_GPIO_PIN;
	rgb_led_ch[2].mode = LEDC_HIGH_SPEED_MODE;
	rgb_led_ch[2].timer = LEDC_TIMER_0;

	// configuring timer 0
	ledc_timer_config_t timer_0_conf;
	timer_0_conf.timer_num = LEDC_TIMER_0;
	timer_0_conf.duty_resolution = LEDC_TIMER_8_BIT;
	timer_0_conf.freq_hz = 1000;
	timer_0_conf.clk_cfg = LEDC_APB_CLK;
	timer_0_conf.speed_mode = LEDC_HIGH_SPEED_MODE;
	timer_0_conf.deconfigure = false;
	if( ledc_timer_config(&timer_0_conf) != ESP_OK)
	{
		return false;
	}

	// Initializing ledc channels
	for(uint8_t i =0; i < RGB_LED_CHANNEL_NUM; i++)
	{
		ledc_channel_config_t ledc_ch = {
			.channel = rgb_led_ch[i].channel,
			.speed_mode = rgb_led_ch[i].mode,
			.gpio_num = rgb_led_ch[i].gpio,
			.timer_sel = rgb_led_ch[i].timer,
			.duty = 0,
			.hpoint = 0
		};
		if( ledc_channel_config(&ledc_ch) != ESP_OK )
		{
			return false;
		}
	}
	led_channels_initialized = true;
	printf("PWM channels are initialized successfully\n");
	return true;
}

/**
 * This function sets the color of the RGB led based upon
 * the duty cycle for each color passed.
 * Input parameters should be in the range of 8bits ( 0-255)
 */
static bool rgb_led_controller_set_color(uint8_t red, uint8_t green, uint8_t blue)
{
	//setting the duty cycle for red led channel
	if( ledc_set_duty(rgb_led_ch[0].mode, rgb_led_ch[0].channel, red) != ESP_OK)
		return false;
	if( ledc_update_duty(rgb_led_ch[0].mode, rgb_led_ch[0].channel) != ESP_OK)
		return false;
	//printf("Red color set succesdsfully\n");


	//setting the duty cycle for green led channel
	if( ledc_set_duty(rgb_led_ch[1].mode, rgb_led_ch[1].channel, green) != ESP_OK)
		return false;
	if( ledc_update_duty(rgb_led_ch[1].mode, rgb_led_ch[1].channel) != ESP_OK)
		return false;
	//printf("Red color set succesdsfully\n");


	//setting the duty cycle for red led channel
	if( ledc_set_duty(rgb_led_ch[2].mode, rgb_led_ch[2].channel, blue) != ESP_OK)
		return false;
	if( ledc_update_duty(rgb_led_ch[2].mode, rgb_led_ch[2].channel) != ESP_OK)
		return false;
	//printf("Red color set succesdsfully\n");

	return true;
}













// Public functions go below the private/static functions
// Note: a description of public funcitons is not necessary
// as it is already included in the header file.
void rgb_led_controller_wifi_app_started(void)
{
	// setting the color to white
	if(!led_channels_initialized)
		rgb_led_controller_channel_init();
	if(!rgb_led_controller_set_color(255,255,252) )
		printf("Error in setting the color\n");
}

void rgb_led_controller_http_server_started(void)
{
	// setting the color to yellow
	if(!led_channels_initialized)
		rgb_led_controller_channel_init();
	if(!rgb_led_controller_set_color(255,255,0) )
		printf("Error in setting the color\n");
}

void rgb_led_controller_wifi_connected(void)
{
	// setting the color to cyan
	if(!led_channels_initialized)
		rgb_led_controller_channel_init();
	if(!rgb_led_controller_set_color(0,255,255) )
		printf("Error in setting the color\n");
}

void rgb_led_controller_normal_state(void)
{
	// setting the color to cyan
	if(!led_channels_initialized)
		rgb_led_controller_channel_init();
	if(!rgb_led_controller_set_color(0,255,0) )
		printf("Error in setting the color\n");
}











// ------------------------- end of file ---------------------