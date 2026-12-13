#include "./MCAL/USART/USART_PRIV.h"
#include "./MCAL/USART/USART.h"


USART_enuERRCODE USART_Init(USARTS_enums USARTx , uint32_t BaudRate)
{

     /////boud rate 
    uint32_t loc_usartDiv = 0;
    uint8_t freq =0;

    RCC_enuPeripheralCLK(GPIOAEN,CLK_ON,AHB1);
    if(USARTx==USART1)
    {
        RCC_enuPeripheralCLK(USART1EN,CLK_ON,APB2);
        RCC_enuGetSysCLKFreq(&freq);
        loc_usartDiv=(freq*freq_multi)/((8*((USARTS[USARTx]->CR1 & (1UL << OVER8) ) *2)) * BaudRate);
        

    }
    else if(USARTx==USART2){
        RCC_enuPeripheralCLK(USART2EN,CLK_ON,APB1);

    }
    else if(USARTx==USART6)
    {
        RCC_enuPeripheralCLK(USART6EN,CLK_ON,APB2);

    }

    if(GPIO_CFGPinMode(GPIOA,GPIO_PIN2,MODE_ALTER) !=GPIO_OK) return USART_ERROR;

    if(GPIO_CFGPinMode(GPIOA,GPIO_PIN3,MODE_ALTER) !=GPIO_OK) return USART_ERROR;
    if(GPIO_enuCFGAltern(GPIOA,GPIO_PIN2,GPIO_PIN2) !=GPIO_OK) return USART_ERROR;
    if(GPIO_enuCFGAltern(GPIOA,GPIO_PIN3,GPIO_PIN3) !=GPIO_OK) return USART_ERROR;
    

    USARTS[USARTx]->CR1 &=~0xFF;

   
                
    USARTS[USARTx]->BRR = BaudRate;
    USARTS[USARTx]->CR1 |= (1<<RE) | (1<<TE);
    USARTS[USARTx]->CR1 |= (1<<RXNEIE);
    USARTS[USARTx]->CR1 |=(1<<TXEIE);
     USARTS[USARTx]->CR1 |=(1<<UE) ;
    USARTS[USARTx]->CR3 |=(1<<DMAT) |(1<<DMAR);

   
    
  

    return USART_OK;
}

USART_enuERRCODE USART_SendData(USARTS_enums USARTx , uint16_t *Data )
{
    // while (!(USARTS[USARTx]->ISR & (1<<TXE)));

USARTS[USARTx]->DR = *Data;
    
    USARTS[USARTx]->CR1 |= (1<<TXEIE);
    USARTS[USARTx]->CR1 |= (1<<TCIE);
    
   
   
    return USART_OK;
}
USART_enuERRCODE USART_ReceiveData(USARTS_enums USARTx , uint16_t *Data )
{
    USARTS[USARTx]->CR1 |= (1<<RXNEIE);
    USARTS[USARTx]->CR1 |= (1<<TCIE);
    *Data = USARTS[USARTx]->DR;

    return USART_OK;
}