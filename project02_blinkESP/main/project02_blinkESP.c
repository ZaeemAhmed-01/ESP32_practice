#include <stdio.h>


#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"


#define BLINK_GPIO 2
void app_main(void)
{
    //Initialize NVS
    // esp_err_t ret = nvs_flash_init();
    // if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
    //   ESP_ERROR_CHECK(nvs_flash_erase());
    //   ret = nvs_flash_init();
    // }
    // ESP_ERROR_CHECK(ret);

    // ESP_LOGI(TAG, "ESP_WIFI_MODE_STA");

    // configure the led gpio as output
    if ( gpio_set_direction( BLINK_GPIO , GPIO_MODE_OUTPUT) != ESP_OK  ) {
        //ESP_LOGE(TAG_GPIO, "Gpio configuration failed");
    }

    while(1) {
        // toggle the led state
        gpio_set_level( BLINK_GPIO , 1 );
        vTaskDelay( 100 / portTICK_PERIOD_MS );
        gpio_set_level( BLINK_GPIO , 0 );
        vTaskDelay( 100 / portTICK_PERIOD_MS );
    }

}
