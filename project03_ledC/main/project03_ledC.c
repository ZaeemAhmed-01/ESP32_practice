#include <stdio.h>
#include "rgb_led_controller.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"



void app_main(void)
{
    while(1)
    {
        rgb_led_controller_wifi_app_started();
        vTaskDelay(pdMS_TO_TICKS(3000));   // delay 1000 ms
        rgb_led_controller_http_server_started();
        vTaskDelay(pdMS_TO_TICKS(3000));   // delay 1000 ms
        rgb_led_controller_wifi_connected();
        vTaskDelay(pdMS_TO_TICKS(3000));   // delay 1000 ms
    }

}
