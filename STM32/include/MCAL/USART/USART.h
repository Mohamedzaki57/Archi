#ifndef USART_H
#define USART_H
#include<stdint.h>
#include<math.h>
#include"./MCAL/GPIO/GPIO.h"
#include"./MCAL/RCC/RCC.h"

typedef enum{

    USART1 ,
    USART2,
    USART6,
    USARTNUM
}USARTS_enums;

typedef enum{

    USART_OK,
    USART_FAILED,
    USART_INVALIDPARAM,
    USART_ERROR
    
}USART_enuErrCode_t;

typedef struct 
{
    
    GPIO_strInit TXPIN;
    GPIO_strInit RXPIN;
    GPIO_port_t port;
    RCC_periph preph;
    RCC_buses bus;
    RCC_enuClkStatus stat;
    uint32_t baud_rate;

    
}USART_strCFG;


USART_enuErrCode_t USART_Init(USARTS_enums USARTx , uint32_t BaudRate);
USART_enuErrCode_t USART_SendData(USARTS_enums USARTx , uint16_t *Data );
USART_enuErrCode_t USART_ReceiveData(USARTS_enums USARTx , uint16_t *Data );
#endif
