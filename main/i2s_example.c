/*
 * SPDX-FileCopyrightText: 2021-2025 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: CC0-1.0
 */

#include <stdio.h>
#include <string.h>
#include "sdkconfig.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/i2s_std.h"
#include "driver/i2c_master.h"
#include "driver/gpio.h"
#include "esp_system.h"
#include "esp_check.h"

static const char *TAG = "i2s";

static i2s_chan_handle_t tx_handle = NULL;


/* Example configurations */
#define EXAMPLE_SAMPLE_RATE     (44100)


/* I2S port and GPIOs */
#define I2S_NUM         (0)
#define I2S_MCK_IO      -1
#define I2S_BCK_IO      13
#define I2S_WS_IO       12
#define I2S_DO_IO       14
#define I2S_DI_IO       -1

static esp_err_t i2s_driver_init(void)
{
    i2s_chan_config_t chan_cfg = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM, I2S_ROLE_MASTER);
    chan_cfg.auto_clear = true; // Auto clear the legacy data in the DMA buffer
    ESP_ERROR_CHECK(i2s_new_channel(&chan_cfg, &tx_handle, NULL));


    i2s_std_config_t std_cfg = {
        .clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(EXAMPLE_SAMPLE_RATE),
        .slot_cfg = I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO),
        .gpio_cfg = {
            .mclk = I2S_MCK_IO,
            .bclk = I2S_BCK_IO,
            .ws = I2S_WS_IO,
            .dout = I2S_DO_IO,
            .din = I2S_DI_IO,
            .invert_flags = {
                .mclk_inv = false,
                .bclk_inv = false,
                .ws_inv = false,
            },
        },
    };

    ESP_ERROR_CHECK(i2s_channel_init_std_mode(tx_handle, &std_cfg));
    ESP_ERROR_CHECK(i2s_channel_enable(tx_handle));
    return ESP_OK;
}

static void i2s_music(void *args)
{
    FILE *fp = fopen("/sdcard/test.wav","rb");
    fseek(fp,36,SEEK_CUR);

    char id[4]={0};
    uint32_t size = 0;
    while(fread(id,sizeof(char),4,fp)){
        if(memcmp(id,"data",4) != 0){
            fread(&size,sizeof(uint32_t),1,fp);
            fseek(fp,size,SEEK_CUR);
        }else{
            fread(&size,sizeof(uint32_t),1,fp);
            break;
        }
    }
    
    char buf[1024];
    size_t read_len = 0;
    size_t bytes_write = 0;
    long have_read = 0;
    while(have_read < size){
        read_len = fread(buf,sizeof(char),1024,fp);
        i2s_channel_write(tx_handle, buf, read_len, &bytes_write, portMAX_DELAY);
        have_read += bytes_write;
    }
    fclose(fp);
    vTaskDelete(NULL);
}


void init_myi2s(void)
{
    printf("i2s es8311 codec example start\n-----------------------------\n");
    /* Initialize i2s peripheral */
    if (i2s_driver_init() != ESP_OK) {
        ESP_LOGE(TAG, "i2s driver init failed");
        abort();
    } else {
        ESP_LOGI(TAG, "i2s driver init success");
    }

    /* Play a piece of music in music mode */
    xTaskCreate(i2s_music, "i2s_music", 4096, NULL, 5, NULL);

}
