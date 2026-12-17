#ifndef SPI_PRIV_H
#define SPI_PRIV_H
#include<stdint.h>

///////////REGISTERS//////////////

//////////CR1////////////
#define CPHA 0
#define CPOL 1
#define MSTR 2
#define BR 3
#define SPE 6
#define LSBFIRST 7
#define SSI 8 
#define SSM 9
#define RXONLY 10
#define DFF 11
#define CRCNEXT 12
#define CRCEN 13
#define BIDIOE 14
#define BIDIMODE 15
///////////CR2/////////////
#define TXEIE 7
#define RXNEIE 6
#define ERRIE 5
#define FRF 4
#define SSOE 2
#define TXDMAEN 1
#define RXDMAEN 0
///////////SR//////////////
#define FRE 8
#define BSY 7
#define OVR 6
#define MODF 5
#define CRCERR 4
#define UDR 3
#define CHSIDE 2
#define TXE 1
#define RXNE 0
////////////DR//////////////
#define DR 0
///////////CRCPR////////////
#define CRCPOLY 0
///////////RXCRCR///////////
#define RXCRC 0
///////////TXCRCR///////////
#define TXCRC 0
//////////I2SCFGR///////////
#define I2SMOD 11
#define I2SE 10
#define I2SCFG 8
#define PCMSYNS 7
#define I2SSTD 4
#define CKPOL 3
#define DATLEN 1
#define CHLEN 0
///////////I2SPR////////////
#define MCKOE 9
#define ODD 8
#define I2SDIV 0
////////////MATH_CFG////////
#define SETBIT(REG,BIT)REG|=(1U<<BIT)
#define CLRBIT(REG,BIT)REG&=~(1U<<BIT)
#define SETMSK(REG,SBIT,VAL)REG|=(VAL<<SBIT)
#define CLRMSK(REG,SBIT,VAL)REG&=~(VAL<<SBIT)
#define CLRREG(REG)REG&=~(0xFFU)
/////////NEEDED///////////
#define FPCLK2 0x0
#define FPCLK4 0x1
#define FPCLK8 0x2 
#define FPCLK16 0x3 
#define FPCLK32 0x4 
#define FPCLK64 0x5
#define FPCLK256 0x7
#define MASK_CLEAR 0xFF 
typedef struct 
{
    volatile uint32_t SPI_CR1;
    volatile uint32_t SPI_CR2;
    volatile uint32_t SPI_SR;
    volatile uint32_t SPI_DR;
    volatile uint32_t SPI_CRCPR;
    volatile uint32_t SPI_RXCRCR;
    volatile uint32_t SPI_TXCRCR;
    volatile uint32_t SPI_I2SCFGR;
    volatile uint32_t SPI_I2SPR;
}SPI_regDef_t;


 SPI_regDef_t * const SPIs[4]={( SPI_regDef_t *)0x40013000UL , ( SPI_regDef_t *)0x40003800UL ,( SPI_regDef_t *)0x40003C00UL,( SPI_regDef_t *)0x40013400UL };





#endif