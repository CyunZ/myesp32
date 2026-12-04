idf_component_register(SRCS "mygatt_server.c" "mygatt_server_src/heart_rate_mock.c" "mygatt_server_src/gatt_svc.c" "mygatt_server_src/gap.c" "mygatt_client.c" "mygmf.c" "i2s_example.c" "myfont.c" "sd_card_example_main.c" "chair.c" "esp_http_client_example.c" "station_example_main.c" "hello_world_main.c" "spi_lcd_touch_example_main.c" "lvgl_demo_ui.c" 
                       PRIV_REQUIRES spi_flash
                       REQUIRES bt esp_driver_i2s fatfs sd_card esp_http_client esp_event esp_wifi nvs_flash esp_driver_gpio esp_driver_ledc esp_timer
                       INCLUDE_DIRS "./mygatt_server_include")
