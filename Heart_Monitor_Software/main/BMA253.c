#include "BMA253.h"

static const char* TAG = "BMA253";
static uint8_t mode_config = 00011100; // This sets it to normal mode and a sleep phase 500ms by default
static sleep_mode_config = 1110// This sets it to  a sleep phase 500ms by default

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

// READ and Write Functions
static esp_err_t write_bma(uint8_t register, uint8_t data){
    spi_transaction_t transaction = {
        .length = WRITE_LENGTH,
        .tx_buffer = &data,
    };
    return (ESP_ERROR_CHECK(spi_device_transmit(device, &transaction)));
}
static esp_err_t read_bma(uint8_t register, uint8t* rx_buff, int rx_length){ //lenght is how many bits to transmit, rx_length is how many bits to recieve
    spi_transaction_t transaction = {
        .length = WRITE_LENGTH,
        .rx_length = rx_length,
        .rx_buffer = rx_buff,
    };
    return (ESP_ERROR_CHECK(spi_device_transmit(device, &transaction)))
}


static esp_err_t set_sleep_duration(bma_sleep_mode_t sleep_mode){// This is to set the sleep mode of the BMA253
    switch(sleep_mode){
        case(sleep_mode1):
            ESP_LOGI(TAG, "Sleep Phase duration in LOW POWER MODE set to 0.5ms");
            sleep_mode_config = 0101;
            return ESP_OK;
            break;
        case(sleep_mode2):
            ESP_LOGI(TAG, "Sleep Phase duration in LOW POWER MODE set to 1ms");
            sleep_mode_config = 0110;
            return ESP_OK;
            break;
        case(sleep_mode3):
            ESP_LOGI(TAG, "Sleep Phase duration in LOW POWER MODE set to 2ms");
            sleep_mode_config = 0111;
            return ESP_OK;
            break;
        case(sleep_mode4):
            ESP_LOGI(TAG, "Sleep Phase duration in LOW POWER MODE set to 4ms");
            sleep_mode_config = 1000;
            return ESP_OK;
            break;
        case(sleep_mode5):
            ESP_LOGI(TAG, "Sleep Phase duration in LOW POWER MODE set to 6ms");
            sleep_mode_config = 1001;
            return ESP_OK;
            break;
        case(sleep_mode6):
            ESP_LOGI(TAG, "Sleep Phase duration in LOW POWER MODE set to 10ms");
            sleep_mode_config = 1010;
            return ESP_OK;
            break;
        case(sleep_mode7):
            ESP_LOGI(TAG, "Sleep Phase duration in LOW POWER MODE set to 25ms");
            sleep_mode_config = 1011;
            return ESP_OK;
            break;
        case(sleep_mode8):
            ESP_LOGI(TAG, "Sleep Phase duration in LOW POWER MODE set to 50ms");
            sleep_mode_config = 1100;
            return ESP_OK;
            break;
        case(sleep_mode9):
            ESP_LOGI(TAG, "Sleep Phase duration in LOW POWER MODE set to 100ms");
            sleep_mode_config = 1101;
            return ESP_OK;
            break;
        case(sleep_mode10):
            ESP_LOGI(TAG, "Sleep Phase duration in LOW POWER MODE set to 500ms");
            sleep_mode_config = 1110;
            return ESP_OK;
            break;
        case(sleep_mode11):
            ESP_LOGI(TAG, "Sleep Phase duration in LOW POWER MODE set to 1s");
            sleep_mode_config = 1111;
            return ESP_OK;
            break;
        default:
            ESP_LOGI(TAG, "Sleep mode configuration on unkown, choose from sleep_mode(1 to 11), current sleep_mode 500ms");
            sleep_mode_config = 1110;
            return ESP_ERROR;
            break;
    }
}
static esp_err_t config_mode(bma_mode_t set_mode){//This is to set the mode of the BMA253

    switch(set_mode){
        case mode1:
            mode_config = set_mode|(sleep_mode>>4);
            ESP_LOGI(TAG, ":Deep suspend mode has been set");
            break;


        case mode2:
            mode_config = set_mode|(sleep_mode>>4);
            ESP_LOGI(TAG, ":suspend mode has been set");
            break;


        case mode3:
            mode_config = set_mode|(sleep_mode>>4);
            ESP_LOGI(TAG, ":normal mode has been set");
            break;


        case mode4:
            write_bma(PMU_LOW_POWER, 01100000); //01100000 is set, to 0x12
            mode_config = set_mode|(sleep_mode>>4);
            ESP_LOGI(TAG, ":standby mode has been set");
            break;


        case mode5:
            write_bma(PMU_LOW_POWER, 00100000); //00100000 is set, to 0x12
            mode_config = set_mode|(sleep_mode>>4);
            ESP_LOGI(TAG, ":lowpower  mode1 has been set");
            break;


        case mode6:
            write_bma(PMU_LOW_POWER, 01100000); //01100000 is set, to 0x12
            mode_config = set_mode|(sleep_mode>>4);
            ESP_LOGI(TAG, ":lowpower  mode2 has been set");
            break;


        default:
            ESP_LOGE(TAG, "Mode configuration is not identified, choose modes (1 to 6)");
            return ESP_ERROR;
            break;
    }
    write_bma(PMU_LPW, mode_config);
    return ESP_OK;
}
static esp_err_t filt_BW_config(filter_bandwidth_t filter_band){ // This is for configuring the filter bandwidth
    if( (filter_band != 7dot81_fw) && (filter_band != 15dot63_fw) && 
        (filter_band != 31dot25_fw) && (filter_band != 62dot5_fw) && 
        (filter_band != 125_fw) && (filter_band != 250_fw) && 
        (filter_band != 500_fw) && (filter_band != 1000_fw)){
            ESP_LOGE(TAG, "Select right bandwidth from [filter_bandwidth_t] ");
            return ESP_ERROR;
        }
    ESP_ERROR_CHECK(write(PMU_BW, filter_band));
    ESP_LOGI(TAG, "Frequency bandwith has been configured:" filter_band);
    return ESP_OK;
}


static esp_err_t BMA_initialize(void){
    ret = write_bma(ACCD_HBW,0x00); // this sets the acceleration data acquistion and data output format
    if(ret != ESP_OK){
        ESP_LOGE(TAG, "Error within BMA_startup. LOCATION[ACCD_HBW]");
        return ESP_ERROR_CHECK(ret);
    }
    ESP_ERROR_CHECK(filt_BW_config());
    ESP_ERROR_CHECK(config_mode());
    ESP_ERROR_CHECK(set_sleep_duration());
}


esp_err_t read_temp_bits(uint8_t* buffer, float &temp){ 
    ESP_ERROR_CHECK(read_bma(ACCD_TEMP, buffer, 8)); // this reads the temperature bits into a buffer
    temp = 23 + (buffer)*0.5;
    ESP_LOGI(TAG, "Temp: " temp);
    return ESP_OK;
}







// TO DO:
// The bandwidth setting and the low power modes setting are depended on each other, 1/2bw = n* t(sleep), if this condition is not met, equal sampling intervals cannot be guaranteed
// create self test function, make it configurable so that you can set the run self tests with a function
// make a offset calibration function, make one of the leds go purple when offset has been calibrated, let the device sit stationary for aleast 5 seconds then offset calibrate. OFC_CTRL (0x36)
// re-read aout registers 0x33 to 0x3C
// create a function that configures ox21 to be either latched or not, set default to unlatched
//configure interrupt pins 0x19, 0x1A, 0X1B
