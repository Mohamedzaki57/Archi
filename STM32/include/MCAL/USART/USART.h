#ifndef USART_H
#define USART_H
#include"./MCAL/GPIO/GPIO.h"
#include"./MCAL/RCC/RCC.h"


typedef enum{

    USART1 ,
    USART2,
    USART6
}USARTS_enums;

typedef enum{

    USART_OK,
    USART_FAILED,
    USART_INVALIDPARAM,
    USART_ERROR
    
}USART_enuERRCODE;

typedef struct 
{
    GPIO_port_t port;
    GPIO_PIN pin;
    
}USART_strCFG;


USART_enuERRCODE USART_Init(USARTS_enums USARTx , uint32_t BaudRate);
USART_enuERRCODE USART_SendData(USARTS_enums USARTx , uint16_t *Data );
USART_enuERRCODE USART_ReceiveData(USARTS_enums USARTx , uint16_t *Data );
#endif
