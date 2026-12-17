#include "./MCAL/SPI/SPI.h" 
#include"./MCAL/SPI/SPI_PRIV.h"
#include"./MCAL/SPI/SPI_CFG.h"

SPI_enuErrCode_t SPI_init(SPI_enuSPIs_t SPIx)
{
    if((uint8_t)SPIx > 4) return SPI_INVALIDPARAM;

    ///////////RCC Confegration////////////////////////////
    if(RCC_enuPeripheralCLK(SPI_arr[SPIx].preph , SPI_arr[SPIx].stat , SPI_arr[SPIx].bus)==RCC_OK)  return SPI_ERROR;
    if(RCC_enuPeripheralCLK(GPIOAEN,CLK_ON,AHB1)!=RCC_OK)   return SPI_ERROR;
    ///////////GPIO Confegration///////////////////////////
    if(GPIO_InitPin(&SPI_arr[SPIx].clk)!=GPIO_OK)   return SPI_ERROR;
    if(GPIO_InitPin(&SPI_arr[SPIx].mosi)!=GPIO_OK)   return SPI_ERROR;
    if(GPIO_InitPin(&SPI_arr[SPIx].miso)!=GPIO_OK)   return SPI_ERROR;
    if(GPIO_InitPin(&SPI_arr[SPIx].nss)!=GPIO_OK)   return SPI_ERROR;
    ////////confegration for the control register 1 ///////
    CLRREG(SPIs[SPIx]->SPI_CR1);
    CLRBIT(SPIs[SPIx]->SPI_CR1 ,SPE);
    SETBIT(SPIs[SPIx]->SPI_CR1,CPOL);
    SETBIT(SPIs[SPIx]->SPI_CR1,MSTR);
    CLRMSK(SPIs[SPIx]->SPI_CR1,BR,FPCLK256);
    SETMSK(SPIs[SPIx]->SPI_CR1,BR,FPCLK8);
    CLRBIT(SPIs[SPIx]->SPI_CR1,LSBFIRST);
    SETBIT(SPIs[SPIx]->SPI_CR1,SSM);
    SETBIT(SPIs[SPIx]->SPI_CR1,SSI);
    CLRBIT(SPIs[SPIx]->SPI_CR1,DFF);
    CLRBIT(SPIs[SPIx]->SPI_CR1,BIDIMODE);
    //////confegration for the control register 2 the DMA //
    CLRREG(SPIs[SPIx]->SPI_CR2);
    SETBIT(SPIs[SPIx]->SPI_CR2,TXDMAEN);
    SETBIT(SPIs[SPIx]->SPI_CR2,RXDMAEN);
    SETBIT(SPIs[SPIx]->SPI_CR2,SSOE);
    SETBIT(SPIs[SPIx]->SPI_CR2,FRF);
    SETBIT(SPIs[SPIx]->SPI_CR2,ERRIE);
    SETBIT(SPIs[SPIx]->SPI_CR2,TXEIE);
    SETBIT(SPIs[SPIx]->SPI_CR2,RXNEIE);
    ////////FINAL STEP///////
    SETBIT(SPIs[SPIx]->SPI_CR1 ,SPE);

    return SPI_OK;
}

