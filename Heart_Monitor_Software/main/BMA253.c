#include "esp_err.h"
#include "esp_log.h"

//Registers 
#define BGW_CHIPID 0X00
#define ACCD_X_LSB 0X02
#define ACCD_X_MSB 0X03
#define ACCD_Y_LSB 0X04
#define ACCD_Y_MSB 0X05
#define ACCD_Z_LSB 0X06
#define ACCD_Z_MSB 0X07
#define ACCD_TEMP 0X08
#define INT_STATUS_0 0X09
#define INT_STATUS_1 0X0A
#define INT_STATUS_2 0X0B
#define INT_STATUS_3 0X0C
#define FIFO_STATUS 0X0E
#define PMU_RANGE 0X0F
#define PMU_BW 0X10
#define PMU_LPW 0X11
#define PMU_LOW_POWER 0X12
#define ACCD_HBW 0X13
#define BGW_SOFTRESET 0X14
#define INT_EN_0 0X16
#define INT_EN_1 0X17
#define INT_EN_2 0X18
#define INT_MAP_0 0X19
#define INT_MAP_1 0X1
A#define INT_MAP_2 0X1B
#define INT_SRC 0X1E
#define INT_OUT_CTRL 0X20
#define INT_RST_LATCH 0X21
#define INT_0 0X22
#define INT_1 0X23
#define INT_2 0X24
#define INT_3 0X25
#define INT_4 0X26
#define INT_5 0X27
#define INT_6 0X28
#define INT_7 0X29
#define INT_8 0X2A
#define INT_9 0X2B
#define INT_A 0X2C
#define INT_B 0X2D
#define INT_C 0X2E
#define INT_D 0X2F
#define FIFO_CONFIG_0 0X30
#define PMU_SELF_TEST 0X32
#define TRIM_NVM_CTRL 0X33
#define BGW_SPI3_WDT 0X34
#define OFC_CTRL 0X36
#define OFC_SETTING 0X37
#define OFC_OFFSET_X 0X38
#define OFC_OFFSET_Y 0X39
#define OFC_OFFSET_Z 0X3A
#define TRIM_GPO 0X3B
#define TRIM_GP1 0X3C
#define FIFO_CONFIG_1 0X3E
#define FIFO_DATA 0X3F

// Modes
#define MODE1 001
#define MODE2 100
#define MODE3 000
#define MODE4 STANDBY_MODE 100 // set low power mode in ox12 to 1
#define MODE5 010 // set low power mode in ox12 to 0
#define MODE6 010 // set low power mode in ox12 to 1 

#define SLEEP_DURATION 1110 // This means that the sensor will read after every half second

#define ACC_G_RANGE1 00000011 //2g range
#define ACC_G_RANGE1 00000101 //4g range
#define ACC_G_RANGE1 00001000 //8g range
#define ACC_G_RANGE1 00001100 //16g range

//PIN config
#define MISO_GPIO GPIO_NUM_13
#define MOSI_GPIO GPIO_NUM_11
#define SCK_GPIO GPIO_NUM_12
#define CS_GPIO GPIO_NUM_10
// VALUES 
#define HIGH 1
#define LOW 0
#define SCK_FREQ 1 * 1000 * 1000
#define QUEUE_SIZE 7
#define SPI_MODE 0 // This determines the CPOL and CPHA
#define WRITE_LENGTH 8
#define SPI_HOST SPI2_HOST
#define FILTER_BW  // Set this to right bandwidth



typedef enum{
    mode1, //Deep suspend mode
    mode2, //suspend mode
    mode3, //normal mode
    mode4, //standby mode
    mode5, //lowpower  mode1
    mode6, //lowpower  mode2
    
}bma_mode_t;


typedef enum{
    sleep_mode1, //0.5ms
    sleep_mode2, //1ms
    sleep_mode3, //2ms
    sleep_mode4, //4ms
    sleep_mode5, //6ms
    sleep_mode6, //10ms
    sleep_mode7, //25ms
    sleep_mode8, //50ms
    sleep_mode9, //100ms
    sleep_mode10, //500ms
    sleep_mode11, //1s
} bma_sleep_mode_t;

static const char* TAG = "BMA253";
static esp_err_t set_sleep_duration(bma_sleep_mode_t sleep_mode){
    
    switch(sleep_mode){
        case(sleep_mode1):
            ESP_LOGI(TAG, "Sleep Phase duration in LOW POWER MODE set to 0.5");
            return ESP_OK;
            break;
        case(sleep_mode2):
            ESP_LOGI(TAG, "Sleep Phase duration in LOW POWER MODE set to 0.5");
            return ESP_OK;
            break;
        case(sleep_mode3):
            ESP_LOGI(TAG, "Sleep Phase duration in LOW POWER MODE set to 0.5");
            return ESP_OK;
            break;
        case(sleep_mode4):
            ESP_LOGI(TAG, "Sleep Phase duration in LOW POWER MODE set to 0.5");
            return ESP_OK;
            break;
        case(sleep_mode5):
            ESP_LOGI(TAG, "Sleep Phase duration in LOW POWER MODE set to 0.5");
            return ESP_OK;
            break;
        case(sleep_mode6):
            ESP_LOGI(TAG, "Sleep Phase duration in LOW POWER MODE set to 0.5");
            return ESP_OK;
            break;
        case(sleep_mode7):
            ESP_LOGI(TAG, "Sleep Phase duration in LOW POWER MODE set to 0.5");
            return ESP_OK;
            break;
        case(sleep_mode8):
            ESP_LOGI(TAG, "Sleep Phase duration in LOW POWER MODE set to 0.5");
            return ESP_OK;
            break;
        case(sleep_mode9):
            ESP_LOGI(TAG, "Sleep Phase duration in LOW POWER MODE set to 0.5");
            return ESP_OK;
            break;
        case(sleep_mode10):
            ESP_LOGI(TAG, "Sleep Phase duration in LOW POWER MODE set to 0.5");
            return ESP_OK;
            break;
        case(sleep_mode11):
            ESP_LOGI(TAG, "Sleep Phase duration in LOW POWER MODE set to 0.5");
            return ESP_OK;
            break;
        default:
            ESP_LOGI(TAG, "Sleep mode configuration on unkown, choose from sleep_mode(1 to 11)")
            return ESP_ERROR;
            break;
    }

}
static esp_err_t config_mode(bma_mode_t set_mode){
    switch(set_mode){
        case mode1:
            ESP_LOGI(TAG, ":Deep suspend mode has been set");
            write_bma(PMU_LPW,)
            return ESP_OK;
            break;


        case mode2:
            ESP_LOGI(TAG, ":suspend mode has been set");
            return ESP_OK;
            break;


        case mode3:
            ESP_LOGI(TAG, ":normal mode has been set");
            return ESP_OK;
            break;


        case mode4:
            ESP_LOGI(TAG, ":standby mode has been set");
            return ESP_OK;
            break;


        case mode5:
            ESP_LOGI(TAG, ":lowpower  mode1 has been set");
            return ESP_OK;
            break;


        case mode6:
            ESP_LOGI(TAG, ":lowpower  mode2 has been set");
            return ESP_OK;
            break;


        default:
            ESP_LOGE(TAG, "Mode configuration is not identified, choose modes (1 to 6)")
            return ESP_ERROR;
            break;


    }
}
esp_err_t set_MODE1(void){
    //Deep suspend mode is entered (left) by writing ‘1’ (‘0’) to the
    //(0x11) deep_suspend bit while (0x11) suspend bit is set to ‘0’
}
esp_err_t set_MODE2(void){
    // Suspend mode is entered (left) by writing ´1´ (´0´) to the (0x11) suspend bit after bit (0x12)
    // lowpower_mode has been set to ‘0’. Although write access to registers is supported at the full
    // interface clock speed (SCL or SCK), a waiting period must be inserted between two consecutive
    // write cycles (please refer also to section 7.2.1)
}
esp_err_t set_MODE3(void){
    //Deep suspend mode is entered (left) by writing ‘1’ (‘0’) to the
    //(0x11) deep_suspend bit while (0x11) suspend bit is set to ‘0’
}
esp_err_t set_MODE4(void){
    // Standby mode is entered (left) by writing ´1´ (´0´) to the (0x11) suspend bit
    // after bit (0x12) lowpower_mode has been set to ‘1’. It is also possible to enter normal mode by
    // performing a softreset as described in chapter 4.8.
}
esp_err_t set_MODE5(void){
    // Low-power mode is entered (left) by writing ´1´ (´0´) to the (0x11) lowpower_en
    // bit with bit (0x12) lowpower_mode set to ‘0’. Read access to registers is possible except from
    // the (0x3F) fifo_data register. However, unless the register access is synchronised with the
    // wake-up phase, the restrictions of the suspend mode apply
}
esp_err_t set_MODE6(void){
    // Low-power mode is entered (left) by writing ´1´ (´0´) to the (0x11) lowpower_en bit with bit (0x12)
    // lowpower_mode set to ‘1’.
}

//every spi master needs spi_bus_config_t, spi_device_interface_config_t
spi_bus_config_t bus_config = {
    .mosi_io_num = MOSI_GPIO,
    .miso_io_num = MISO_GPIO,
    .sclk_io_num = SCK_GPIO,
    .quadwp_io_num = -1,
    .quadhd_io_num = -1,
};


spi_device_handle_t device;
spi_device_interface_config_t dev_config = {
    .clock_speed_hz = SCK_FREQ,
    .mode = SPI_MODE,// there are spio modes 0 to 3
    .spics_io_num = CS_GPIO,
    .queue_size = QUEUE_SIZE,
};


ESP_ERROR_CHECK(spi_bus_initialize(SPI2_HOST, &bus_config, SPI_DMA_CH_AUTO));
ESP_ERROR_CHECK(spi_bus_add_device( SPI2_HOST, &dev_config, &device));

esp_err_t write_bma(uint8_t register, uint8_t data){
    spi_transaction_t transaction = {
        .length = WRITE_LENGTH,
        .tx_buffer = &data,
    };
    ESP_ERROR_CHECK(spi_device_transmit(device, &transaction);)
}
esp_err_t read_bma(uint8_t register, uint8t* rx_buff, int rx_length){ //lenght is how many bits to transmit, rx_length is how many bits to recieve
    spi_transaction_t transaction = {
        .length = WRITE_LENGTH,
        .rx_length = rx_length,
        .rx_buffer = rx_buff,
    };
    ESP_ERROR_CHECK(spi_device_transmit(device, &transaction);)
}


// TO DO:
// set ACCD_HBW(0x13) to 10000000: the MSB bit is for data_high_bw which makes the acceleration filtered,  the 2MSB is for shadow_dis which stops acceleration data from being corrupted by only updating once both the MSB and LSB registers have been read. regisetrs [5:0] are reserved
// set PMU_BW(0x10)[this sets the filter bandwidth] to FILTER_BW
// make function to read Temp sensor(0x08)

