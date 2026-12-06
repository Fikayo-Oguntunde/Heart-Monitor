#include <stdio.h>
#include <stdlib.h>
#include <errno.h> // This is to know what errors come from the remove function
#include "esp_err.h"
#include "esp_vfs_fat.h"
#include "sdmmc_cmd.h"
#include "driver/spi_common.h"
#include "driver/sdspi_host.h"

#define GPIO_CS GPIO_NUM_16
#define GPIO_SCK GPIO_NUM_12
#define GPIO_MISO GPIO_NUM_13
#define GPIO_MOSI GPIO_NUM_11
#define SD_SPI_HOST SPI1_HOST

#define FORMAT_IF_MOUNT_FAILED false
#define MAX_FILE_NUM 5
#define ALLOCATION_SIZE 16 * 1024 ///16kiB
#define ABSOLUTE_PATH  "/sdcard"

static const char* TAG = "SD Card";

typedef struct {
    const char *sd_file_location;
}SD_file_t;
// I am creating this struct that way if for example the MAX30101 wants to send files to the SD card,
// it would only have to pass SD_file_t type as a parameter in the read or write file functions, and that way it would config how the files 
//would be saved
esp_err_t read_file (SD_file_t info_file);
esp_err_t delete_file(SD_file_t info_file);
esp_err_t write_file (SD_file_t info_file, const char* information);