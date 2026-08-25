#include "aht20.h"
#include "stm32f1xx_hal_i2c.h"
//*初始化流程：1.上电后要等待40ms，读取温湿度值之前， 首
//*先要看状态字的校准使能位Bit[3]是否为 1(通
//*过发送0x71可以获取一个字节的状态字)，如果
//*不为1，要发送0xBE命令(初始化)，此命令参数
//*有两个字节， 第一个字节为0x08，第二个字节
//*为0x00。
//! 地址 0x70
#define AHT20_ADDRESS 0x70
static uint8_t data_aht20[6];

void AHT20_Init(void){
    HAL_Delay(40);
    uint8_t status;

    HAL_I2C_Master_Receive(&hi2c1, AHT20_ADDRESS, &status, 1, 100);
    if((status & 0x08) == 0){
        uint8_t init_cmd[3] = {0xBE, 0x08, 0x00};
        HAL_I2C_Master_Transmit(&hi2c1, AHT20_ADDRESS, init_cmd, 3, 100);
    }
}

//*2.直接发送 0xAC命令(触发测量)，此命令参数
//*有两个字节，第一个字节为 0x33，第二个字节
//*为0x00。等待75ms待测量完成，忙状态Bit[7]为0，然后可以读取六个字节(发0X71即可以读取)。


void AHT20_Measure(void){
    //!发送测量命令
    static uint8_t message[3] = {0xAC, 0x33, 0x00};
    HAL_I2C_Master_Transmit_DMA(&hi2c1, AHT20_ADDRESS, message, 3);
} 

void AHT20_Receive(void){
    //!等待75ms后读取数据
    HAL_Delay(75);
    HAL_I2C_Master_Receive_DMA(&hi2c1, AHT20_ADDRESS, data_aht20, 6);
}

void AHT20_Analyze(float *temperature, float *humidity){
    if((data_aht20[0] & 0x80) == 0){
        uint32_t raw_humidity = (uint32_t)((data_aht20[3] & 0xF0)>>4) + (uint32_t)(data_aht20[2]<<4) + (uint32_t)(data_aht20[1]<<12);
        uint32_t raw_temperature = (uint32_t)(data_aht20[5]) + (uint32_t)(data_aht20[4]<<8) + (uint32_t)((data_aht20[3]&0x0F)<<16);
        *temperature = ((float)raw_temperature / (1<<20))*200 - 50;
        *humidity = ((float)raw_humidity / (1<<20))*100;
    }
    else{
        *temperature = 66;
        *humidity = 66;
    }
}