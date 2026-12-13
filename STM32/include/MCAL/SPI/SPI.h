#ifndef SPI_H
#define SPI_H
#include<stdint.h>
#include"./MCAL/GPIO/GPIO.h"

typedef enum{

    SPI_OK,
    SPI_INVALIDPARAM,
    SPI_FAILED,
    SPI_NULLPTR,
    SPI_TIMEOUT
}SPI_enuErrCode_t;

typedef struct 
{
    GPIO_port_t port;
    GPIO_PIN mosi;
    GPIO_PIN miso;
    GPIO_PIN nss;
    GPIO_PIN clk;
    GPIO_mode_t mode;
    GPIO_outType_t type;
    GPIO_altrntv_t altr;


}SPI_strCfg_t;

typedef enum{
    SPI1,
    SPI2,
    SPI3,
    SPI4
}SPI_enuSPIs_t;

SPI_enuErrCode_t SPI_init(SPI_strCfg_t*);
SPI_enuErrCode_t SPI_receive() ;
SPI_enuErrCode_t SPI_send();
SPI_enuErrCode_t SPI_;



#endif