
#include "freertos/FreeRTOS.h"   // ← add this as the very first ESP-IDF include
#include "freertos/task.h"
#include "freertos/event_groups.h"
#include "http_server.h"
#include "esp_http_server.h"
#include "esp_log.h"



const char *TAG = "HTTP_server_app";

httpd_handle_t http_server_handler = NULL;    // main instance to deal with the server

httpd_config_t http_server_config = HTTPD_DEFAULT_CONFIG();
 
extern const unsigned char mypic_start[] asm("_binary_me_jpeg_start");
extern const unsigned char mypic_end[]   asm("_binary_me_jpeg_end");






esp_err_t my_uri_handler(httpd_req_t *req)
{
    // Handle the request
    // sending the response



    const uint8_t *my_pic_s = mypic_start;
    const uint8_t *my_pic_e = mypic_end;

    size_t logo_size = (my_pic_s - my_pic_e);

    httpd_resp_set_type(req, "image/jpeg");

    httpd_resp_send(
        req,
        (const char *)my_pic_s,
        logo_size
    );

    ESP_LOGI(TAG, "request recieved ");
    httpd_resp_send(req, "Hello from ESP32 !", 18);
    ESP_LOGI(TAG, "response sent ");


    // Return ESP_OK if the request was handled successfully
    return ESP_OK;

    // Return an error code to close the connection
    // return ESP_FAIL;
}

httpd_uri_t my_uri = {
    .uri       = "/",
    .method    = HTTP_GET,
    .handler   = my_uri_handler,
    .user_ctx  = NULL
};



void http_server_app(void* params)
{

    http_server_config.server_port = 61234;
    http_server_config.max_open_sockets = 2;
    http_server_config.max_uri_handlers = 2;


    if( httpd_start( &http_server_handler, &http_server_config) == ESP_OK )
    {
        ESP_LOGI(TAG, " http server started successfully ");
    }
    else
    {
        ESP_LOGI(TAG, " http server has failed to start");
    }


    if ( httpd_register_uri_handler(http_server_handler, &my_uri) == ESP_OK)
    {
        ESP_LOGI(TAG, " http server URI registered successfully ");
    }
    else 
    {
        ESP_LOGI(TAG, " http server URI handler has failed to registered");
    }

    while(1)
    {
        vTaskDelay(1000);
    }
}













void http_app_start(void)
{
    if( xTaskCreate( http_server_app, "http_app_server_task", 2*1024, NULL, 4, NULL) == pdPASS)
    {
        ESP_LOGI(TAG, "http server task created successfully");
    }
    else
    {
        ESP_LOGI(TAG, "http server task created not successfully");
    }
}