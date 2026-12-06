#include "SDcard.h"


sdmmc_host_t sdmmc_host= SPSPI_HOST_DEFAULT();
sdmmc_host.slot = SD_SPI_HOST;



spi_bus_config_t spi_bus = {
    .mosi_io_num = GPIO_MOSI,
    .miso_io_num = GPIO_MISO,
    .sclk_io_num = GPIO_SCK,
    .quadwp_io_num = -1,
    .quadhd_io_num = -1,
    .max_transfer_sz = 4000,
}; 
ESP_ERROR_CHECK(spi_bus_initialize(SD_SPI_HOST, &spi_bus, SPI_DMA_CH_AUTO));

sdspi_device_config_t sd_device = SDSPI_DEVICE_CONFIG_DEFAULT();
sd_device.host_id = SD_SPI_HOST;
sd_device.gpio_cs = GPIO_CS;

esp_vfs_fat_sdmmc_mount_config_t fatfs_config ={
    .format_if_mount_failed = FORMAT_IF_MOUNT_FAILED,
    .max_files = MAX_FILE_NUM,
    .allocation_unit_size = ALLOCATION_SIZE, //This is the size of the cluster, since t
    .use_one_fat = false, // I want 2 FATs to create redundancy also its convention
};
sdmmc_card_t *card;
ESP_ERROR_CHECK(esp_vfs_fat_sdspi_mount(ABSOLUTE_PATH, &sdmmc_host, &sd_device, &fatfs_config, &card));


// SD card operations:"r" — read an existing file.
// "w" — write; create the file or erase its existing contents.
// "a" — append; create it if needed, and write at the end.
// "r+" — read and write an existing file.
// "w+" — read and write; create or erase the file.
// "a+" — read and append; create it if needed.



esp_err_t read_file (SD_file_t info_file){
    FILE *file = fopen(info_file.sd_file_location, "r"); // "w" mean that the file is being read
    if(info_file.sd_file_location == NULL){
         ESP_LOGE(TAG, "SET SD file location");
    }if (file == NULL){ 
        ESP_LOGE(TAG, "There is no file at SD file destination, Recheck SD file destination");
        return ESP_ERROR;
    }
    char buf[1024];
    while(fgets(buf, sizeof buf, file)!=NULL){
        //Figure out a way to make this display on the LCD screen;
    }
    return ESP_OK;
}

esp_err_t delete_file(SD_file_t info_file){
    if(remove(info_file.sd_file_location) == 0){ // this means that the files has been removed, If the return value of remove() isnt 0 there was a problem
        ESP_LOGI(TAG, "File at" info_file.sd_file_location "deleted");
        return ESP_OK;
    }else{
        ESP_LOGE(TAG, "Couldnt delete file, FILE may not exist or cannot be deleted")
        return ESP_ERROR;
    }
}


esp_err_t write_file (SD_file_t info_file, const char* information){
    FILE *file = fopen(info_file.sd_file_location, "w"); // "w" mean that the file is being written
    if(file == NULL){
        ESP_LOGE(TAG, "SD file path location invalid or there is no more space");
        return ESP_ERROR;
    }
    int char_count;
    if((char_count = fprintf(file, information))<0){// this writes the file
        ESP_LOGE(TAG, "there was an error writing your file.");
        return ESP_ERROR;
    }else if(fclose(file)!= 0){// closes the file
        ESP_LOGE(TAG, "there was an error closing your file.");
        return ESP_ERROR;
    }
    ESP_LOGI(TAG, "File written at" info_file.sd_file_location ": char count" char_count);
    return ESP_OK;
}
