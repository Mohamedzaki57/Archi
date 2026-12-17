#ifndef USART_CFG_H
#define USART_CFG_H

#include "./MCAL/USART/USART_PRIV.h"
#include "./MCAL/USART/USART.h"


USART_strCFG USART_arr[USARTNUM]={

    [USART1]={
        .TXPIN={
            .Init_pin=GPIO_PIN2,
            .Init_port=GPIOA,
            .Init_AFR=GPIO_AFR7,
            .Init_mode=MODE_ALTER,
            .Init_outType=PUSHPULL,
            .Init_PUPD=PULLUP,
        },
        .RXPIN={
            .Init_pin=GPIO_PIN2,
            .Init_port=GPIOA,
            .Init_AFR=GPIO_AFR7,
            .Init_mode=MODE_ALTER,
            .Init_outType=PUSHPULL,
            .Init_PUPD=PULLUP,
        },
        .preph=USART1EN,
        .bus=APB2,
        .stat=CLK_ON,
        .baud_rate=9600
    },
    [USART2]={
        .TXPIN={
            .Init_pin=GPIO_PIN2,
            .Init_port=GPIOA,
            .Init_AFR=GPIO_AFR5,
            .Init_mode=MODE_ALTER,
            .Init_outType=PUSHPULL,
            .Init_PUPD=PULLUP,
        },
        .RXPIN={
            .Init_pin=GPIO_PIN2,
            .Init_port=GPIOA,
            .Init_AFR=GPIO_AFR5,
            .Init_mode=MODE_ALTER,
            .Init_outType=PUSHPULL,
            .Init_PUPD=PULLUP,
        },
        .preph=USART1EN,
        .bus=APB2,
        .stat=CLK_ON

    },
    [USART6]={
        .TXPIN={
            .Init_pin=GPIO_PIN2,
            .Init_port=GPIOA,
            .Init_AFR=GPIO_AFR5,
            .Init_mode=MODE_ALTER,
            .Init_outType=PUSHPULL,
            .Init_PUPD=PULLUP,
        },
        .RXPIN={
            .Init_pin=GPIO_PIN2,
            .Init_port=GPIOA,
            .Init_AFR=GPIO_AFR5,
            .Init_mode=MODE_ALTER,
            .Init_outType=PUSHPULL,
            .Init_PUPD=PULLUP,
        },
        .preph=USART1EN,
        .bus=APB2,
        .stat=CLK_ON

    }
};



#endif
