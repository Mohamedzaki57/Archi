#include "./MCAL/USART/USART_PRIV.h"
#include "./MCAL/USART/USART.h"
#include"./MCAL/RCC/RCC.h"
#include"./MCAL/GPIO/GPIO.h"

USART_enuERRCODE USART_Init(USARTS_enums USARTx , uint32_t BaudRate)
{

    RCC_enuPeripheralCLK(GPIOAEN,CLK_ON,AHB1);
    if(USARTx==USART1)
    RCC_enuPeripheralCLK(USART1EN,CLK_ON,APB2);
    else if(USARTx==USART2)
    RCC_enuPeripheralCLK(USART2EN,CLK_ON,APB1);
    else if(USARTx==USART6)
    RCC_enuPeripheralCLK(USART6EN,CLK_ON,APB2);

    GPIO_CFGPinMode(GPIOA,)

    USARTS[USARTx]->BRR = BaudRate;
    USARTS[USARTx]->CR1 |= (1<<UE) | (1<<RE) | (1<<TE);
    USARTS[USARTx]->CR1 |= (1<<RXNEIE);
    USARTS[USARTx]->CR3 |=(1<<DMAT) |(1<<DMAR);

   
    
  

    return USART_OK;
}

USART_enuERRCODE USART_SendData(USARTS_enums USARTx , uint16_t *Data )
{
    while (!(USART1->ISR & TXE_FLAG))

USARTS[USARTx]->DR = *Data;
    
    USARTS[USARTx]->CR1 |= (1<<TXEIE);
    UARTS[USARTx]->CR1 |= (1<<TCIE);
    
   
   
    return USART_OK;
}
USART_enuERRCODE USART_ReceiveData(USARTS_enums USARTx , uint16_t *Data )
{
    USARTS[USARTx]->CR1 |= (1<<RXNEIE);
    USARTS[USARTx]->CR1 |= (1<<TCIE);
    *Data = USARTS[USARTx]->DR;

    return USART_OK;
}