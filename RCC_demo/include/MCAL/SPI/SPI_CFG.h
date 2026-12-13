#ifndef SPI_CFG_H
#define SPI_CFG_H
#include"./MCAL/SPI/SPI.h"

const SPI_strCfg_t SPIx[3]{
    [0]={
        .mosi=GPIO_PIN5,
        .miso=GPIO_PIN6,
        .port=GPIOA,
        .type=OPENDRAIN,
        .altr=GPIO_AFR5,
        
    },
        [1]={
        .mosi=GPIO_PIN5,
        .miso=GPIO_PIN6,
        .port=GPIOA,
        .type=OPENDRAIN,
        .altr=GPIO_AFR5,
        
    },
        [2]={
        .mosi=GPIO_PIN5,
        .miso=GPIO_PIN6,
        .port=GPIOA,
        .type=OPENDRAIN,
        .altr=GPIO_AFR5,
        
    },
}
#endif