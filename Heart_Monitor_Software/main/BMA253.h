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
#define MODE1 00100000 //Deep suspend mode
#define MODE2 10000000 //suspend mode
#define MODE3 00000000 //normal mode
#define MODE4 10000000 //standby mode: set low power mode in ox12 to 1
#define MODE5 01000000 //lowpower  mode1: set low power mode in ox12 to 0
#define MODE6 01000000 //lowpower  mode2: set low power mode in ox12 to 1 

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


//Notes, by default the sleeptimer_mode is set to 1 for equidistant time sampling. SET in register 0x12(PMU_LOW_POWER)
typedef enum{
    uint8_t mode1 = MODE1, //Deep suspend mode
    uint8_t mode2 = MODE2, //suspend mode
    uint8_t mode3 = MODE3, //normal mode
    uint8_t mode4 = MODE4, //standby mode
    uint8_t mode5 = MODE5, //lowpower  mode1
    uint8_t mode6 = MODE6, //lowpower  mode2
    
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
typedef enum{
    uint8_t 7dot81_fw = 0x08,
    uint8_t 15dot63_fw = 0x09,
    uint8_t 31dot25_fw = 0x0A,
    uint8_t 62dot5_fw = 0x0B,
    uint8_t 125_fw = 0x0C,
    uint8_t 250_fw = 0x0D,
    uint8_t 500_fw = 0x0E,
    uint8_t 1000_fw = 0x0F,
}filter_bandwidth_t;