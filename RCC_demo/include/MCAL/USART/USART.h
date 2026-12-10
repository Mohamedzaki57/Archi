#ifndef USART_H
#define USART_H


typedef enum{

    USART1 ,
    USART2,
    USART6
}USARTS_enums;

typedef enum{

    USART_OK,
    USART_FAILED,
    USART_INVALIDPARAM,
    
}USART_enuERRCODE;



USART_enuERRCODE USART_Init(USARTS_enums USARTx , uint32_t BaudRate);
USART_enuERRCODE USART_SendData(USARTS_enums USARTx , uint16_t *Data );
USART_enuERRCODE USART_ReceiveData(USARTS_enums USARTx , uint16_t *Data );
#endif
