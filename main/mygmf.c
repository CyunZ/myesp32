#include "esp_gmf_pipeline.h"
#include "esp_gmf_pool.h"
#include "esp_gmf_io_file.h"
#include "esp_gmf_io_i2s_pdm.h"
#include "freertos/FreeRTOS.h"
#include "esp_gmf_audio_dec.h"
#include "esp_gmf_rate_cvt.h"
#include "gmf_loader_setup_defaults.h"


void mygmf_playmp3(){
    esp_gmf_pool_handle_t pool;
    esp_gmf_pool_init(&pool);

    gmf_loader_setup_all_defaults(pool);

    file_io_cfg_t file_io_cfg = FILE_IO_CFG_DEFAULT();
    file_io_cfg.dir        = ESP_GMF_IO_DIR_READER;
    file_io_cfg.cache_size = 4 * 1024;
    file_io_cfg.cache_caps = MALLOC_CAP_DMA;

    esp_gmf_io_handle_t file_io_handle = NULL;
    esp_gmf_io_file_init(&file_io_cfg, &file_io_handle);
    

    esp_audio_simple_dec_cfg_t dec_cfg = DEFAULT_ESP_GMF_AUDIO_DEC_CONFIG();
    dec_cfg.dec_type = ESP_AUDIO_SIMPLE_DEC_TYPE_MP3;
    esp_gmf_element_handle_t audio_decoder_handle = NULL;
    esp_gmf_audio_dec_init(&dec_cfg, &audio_decoder_handle);
 
    esp_ae_rate_cvt_cfg_t rate_cvt_cfg = DEFAULT_ESP_GMF_RATE_CVT_CONFIG();
    esp_gmf_element_handle_t audio_rate_cvt_handle = NULL;
    esp_gmf_rate_cvt_init(&rate_cvt_cfg, &audio_rate_cvt_handle);
    esp_gmf_rate_cvt_set_dest_rate(audio_rate_cvt_handle, 44100);


    extern i2s_chan_handle_t tx_handle;
    i2s_pdm_io_cfg_t i2s_pdm_io_cfg = ESP_GMF_IO_I2S_PDM_CFG_DEFAULT();
    i2s_pdm_io_cfg.dir      = ESP_GMF_IO_DIR_WRITER;
    i2s_pdm_io_cfg.pdm_chan = tx_handle;

    esp_gmf_io_handle_t i2s_io_handle = NULL;
    esp_gmf_io_i2s_pdm_init(&i2s_pdm_io_cfg, &i2s_io_handle);

    esp_gmf_pool_register_io(pool, file_io_handle, "myio");
    esp_gmf_pool_register_element(pool, audio_decoder_handle, NULL);
    esp_gmf_pool_register_element(pool, audio_rate_cvt_handle, NULL);
    esp_gmf_pool_register_io(pool, i2s_io_handle, "myi2s");


    const char *el_names[] = {"aud_dec", "aud_rate_cvt"};
    esp_gmf_pipeline_handle_t pipe = NULL;
    esp_gmf_pool_new_pipeline(pool, "myio", el_names, 2, "myi2s", &pipe);

    esp_gmf_task_handle_t task = NULL;
    esp_gmf_task_cfg_t task_cfg = DEFAULT_ESP_GMF_TASK_CONFIG();
    task_cfg.thread.stack = 8 * 1024;
    task_cfg.name = "player_task";
    esp_gmf_task_init(&task_cfg, &task);

    esp_gmf_pipeline_bind_task(pipe, task);
    esp_gmf_pipeline_loading_jobs(pipe);
    // esp_gmf_pipeline_set_event(pipe, my_event_cb, my_ctx);

    esp_gmf_pipeline_set_in_uri(pipe, "/sdcard/test.mp3");
    esp_gmf_pipeline_run(pipe);
}