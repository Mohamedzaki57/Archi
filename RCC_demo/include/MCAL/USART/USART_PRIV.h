#ifndef USART_PRIV_H
#define USART_PRIV_H
#include<stdint.h>

//usart 6 0x4001 1400 - 0x4001 17FF
//usart 1 0x4001 1000 - 0x4001 13FF
//usart 2 0x4000 4400 - 0x4000 47FF

typedef struct{

    uint32_t USART_SR;
    uint32_t USART_DR;
    uint32_t USART_BRR;
    uint32_t USART_CR1;
    uint32_t USART_CR2;
    uint32_t USART_CR3;
   
}

#endif
