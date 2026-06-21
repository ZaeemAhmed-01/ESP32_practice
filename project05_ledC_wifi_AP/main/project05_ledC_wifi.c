#include <stdio.h>
#include "rgb_led_controller.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "app_wifi_task.h"
#include "esp_log.h"
#include "nvs_flash.h"


void app_main(void)
{

    // why I need to do this for using the wifi
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);



    // application started
    rgb_led_controller_normal_state();
    vTaskDelay(pdMS_TO_TICKS(2000));
    


    // start wifi 
    ESP_LOGI("WIFI", "Starting the wifi application task .....");
    start_wifi_task();

    vTaskDelete(NULL);


    while(1)
    {




    }

}
