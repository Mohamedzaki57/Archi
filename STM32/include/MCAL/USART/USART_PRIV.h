#ifndef USART_PRIV_H
#define USART_PRIV_H
#include <stdint.h>

//////////////Registers///////////

//////SR/////////////
#define PE 0
#define FE 1
#define NF 2
#define ORE 3
#define IDLE 4
#define RXNE 5
#define TC 6
#define TXE 7
#define LBD 8
#define CTS 9
///////DR
#define DR 0
//////////BRR
#define DIV_Fraction 0
#define DIV_Mantissa 4
// cr1
#define SBK 0
#define RWU 1
#define RE 2
#define TE 3
#define IDLEIE 4
#define RXNEIE 5
#define TCIE 6
#define TXEIE 7
#define PEIE 8
#define PS 9
#define PCE 10
#define WAKE 11
#define M 12
#define UE 13
#define OVER8 15
////CR2
#define ADD 0
#define LBDL 5
#define LBDIE 6
#define LBCL 8
#define CPHA 9
#define CPOL 10
#define CLKEN 11
#define STOP 12
#define LINEN 14
///////CR3
#define EIE 0
#define IREN 1
#define IRLP 2
#define HDSEL 3
#define NACK 4
#define SCEN 5
#define DMAR 6
#define DMAT 7
#define RTSE 8
#define CTSE 9
#define CTSIE 10
#define ONEBIT 11
//////////GTPR////////////////////
#define PSC 0
#define GT 8
////////////MATH_CFG//////////////
#define SETBIT(REG,BIT)REG|=(1U<<BIT)
#define CLRBIT(REG,BIT)REG&=~(1U<<BIT)
#define GETBIT(REG,BIT)REG&(1U<<BIT)
#define SETMSK(REG,SBIT,VAL)REG|=(VAL<<SBIT)
#define CLRMSK(REG,SBIT,VAL)REG&=~(0xFFU<<SBIT)
#define CLRREG(REG)REG&=~(0xFFU)
//////////NEEDED//////////////////
#define freq_multi 100U
#define PSC2 1U
#define PSC4 2U
#define PSC6 3U

typedef struct
{

    volatile uint32_t SR;
    volatile uint32_t USART_DR;
    volatile uint32_t BRR;
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t CR3;
    volatile uint32_t GTPR;

} USART_REG;

USART_REG *const USARTS[3] = {(USART_REG *)0x4001000UL, (USART_REG *)0x40004400, (USART_REG *)0x400114000UL};

#endif
