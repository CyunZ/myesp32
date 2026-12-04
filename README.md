# myesp32
教学用ESP-IDF项目

## 视频网址：
[哔哩哔哩](https://www.bilibili.com/video/BV1qYCXBXE6u)、
[YouTube](https://www.youtube.com/watch?v=PJSwy0YHfD0&list=PLDCfQ4SNjQsPGv5NrDcw5GhgbqzC75SeA)

## 初次使用要配置一下menuconfig
1.Flash大小（ESPTOOLPY_FLASHSIZE）：选择对应的大小  
2.分区表（PARTITION_TABLE_TYPE）：选custom partition table CSV   
3.LVGL关联SD卡（LV_USE_FS_STDIO）：勾选，LV_FS_STDIO_LETTER填65，LV_FS_STDIO_PATH填/sdcard  
4.GMF解码器（GMF_AUDIO_CODEC_INIT_DECODER）：勾选，选MP3解码器  
5.蓝牙（BT_ENABLED）：勾选，BT_HOST选NimBLE-BLE Only