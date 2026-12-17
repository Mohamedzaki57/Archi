#ifndef SPI_H
#define SPI_H
#include<stdint.h>
#include"./MCAL/GPIO/GPIO.h"
#include"./MCAL/RCC/RCC.h"

typedef enum{

    SPI_OK,
    SPI_INVALIDPARAM,
    SPI_FAILED,
    SPI_NULLPTR,
    SPI_ERROR,
    SPI_TIMEOUT 
}SPI_enuErrCode_t;

typedef struct 
{
  
    GPIO_strInit mosi;
    GPIO_strInit miso;
    GPIO_strInit nss;
    GPIO_strInit clk;
    RCC_enuClkStatus stat;
    RCC_periph preph;
    RCC_buses bus;


}SPI_strCfg_t;

typedef enum{
    SPI1,
    SPI2,
    SPI3,
    SPI4, 
    SPINUMS
}SPI_enuSPIs_t;

SPI_enuErrCode_t SPI_init(SPI_enuSPIs_t);
SPI_enuErrCode_t SPI_enuSendReceive(SPI_enuSPIs_t);
SPI_enuErrCode_t SPI_send();
SPI_enuErrCode_t SPI_;



#endif