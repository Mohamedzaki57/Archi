#include "./MCAL/USART/USART_PRIV.h"
#include "./MCAL/USART/USART.h"
#include"./MCAL/USART/USART_CFG.h"

USART_enuErrCode_t USART_Init(USARTS_enums USARTx )
{

    if((uint8_t)USARTx>2) return USART_INVALIDPARAM;

    ///////////////rcc configration/////////////////////////
    if(RCC_enuPeripheralCLK(&USART_arr[USARTx].TXPIN.Init_port,USART_arr[USARTx].stat,USART_arr[USARTx].bus) !=RCC_OK) return USART_ERROR;
    if(RCC_enuPeripheralCLK(&USART_arr[USARTx].RXPIN.Init_port,USART_arr[USARTx].stat,USART_arr[USARTx].bus) !=RCC_OK) return USART_ERROR;
    if(RCC_enuPeripheralCLK(USART_arr[USARTx].preph,USART_arr[USARTx].stat,USART_arr[USARTx].bus) !=RCC_OK) return USART_ERROR;
    /////////////////gpio cnfg//////////////////////////////
    if(GPIO_InitPin(&USART_arr[USARTx].TXPIN) !=GPIO_OK) return USART_ERROR;
    if(GPIO_InitPin(&USART_arr[USARTx].RXPIN) !=GPIO_OK) return USART_ERROR;
    /////////////////////control register confg/////////////
    CLRREG(USARTS[USARTx]->CR1)
    SETBIT(USARTS[USARTx]->CR1,RE);
    SETBIT(USARTS[USARTx]->CR1,TE);
    SETBIT(USARTS[USARTx]->CR1,IDLEIE);
    SETBIT(USARTS[USARTx]->CR1,RXNEIE);
    SETBIT(USARTS[USARTx]->CR1,PCE);
    CLRBIT(USARTS[USARTx]->CR1,M);
    CLRBIT(USARTS[USARTx]->CR1,OVER8);
    ////////////////////control register 2 confg////////////
    CLRREG(USARTS[USARTx]->CR2);
    ////////////////////control register 3 confg////////////
    CLRREG(USARTS[USARTx]->CR3);
    SETBIT(USARTS[USARTx]->CR3,DMAR);
    SETBIT(USARTS[USARTx]->CR3,DMAT);
    ////////////////////baud rate confg/////////////////////
    uint32_t freq =0;
    uint32_t loc_usartdiv = 0;   
    uint32_t loc_divfrac=0;
    uint32_t loc_divMantissa=0;
    if(RCC_enuGetSysCLKFreq(&freq) !=RCC_OK) return USART_ERROR;
    loc_usartdiv=(freq*freq_multi)/(8* (2 * GETBIT(USARTS[USARTx]->CR1,OVER8)) * USART_arr[USARTx].baud_rate);
    loc_divfrac = round((loc_usartdiv%(10*freq_multi))/freq_multi);
    loc_divMantissa=(loc_usartdiv/freq_multi);
    SETMSK(USARTS[USARTx]->BRR,DIV_Fraction,loc_divfrac);
    SETMSK(USARTS[USARTx]->BRR,DIV_Fraction,loc_divMantissa);
    ////////////gard time and prescaler register////////////
    CLRREG(USARTS[USARTx]->GTPR);
    SETMSK(USARTS[USARTx]->GTPR,PSC,PSC2);
    /////////////////////FINAL STEP/////////////////////////
    SETBIT(USARTS[USARTx]->CR1,UE);

  
    return USART_OK;
}

USART_enuErrCode_t USART_SendData(USARTS_enums USARTx , uint16_t *Data )
{
    

USARTS[USARTx]->DR = *Data;
    
    USARTS[USARTx]->CR1 |= (1<<TXEIE);
    USARTS[USARTx]->CR1 |= (1<<TCIE);
    
   
   
    return USART_OK;
}
USART_enuErrCode_t USART_ReceiveData(USARTS_enums USARTx , uint16_t *Data )
{
    USARTS[USARTx]->CR1 |= (1<<RXNEIE);
    USARTS[USARTx]->CR1 |= (1<<TCIE);
    *Data = USARTS[USARTx]->DR;

    return USART_OK;
}