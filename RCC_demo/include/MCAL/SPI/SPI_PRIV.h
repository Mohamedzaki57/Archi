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

typedef struct 
{
    volatile uint32_t SPI_CR1;
    volatile uint32_t SPI_SR;
    volatile uint32_t SPI_DR;
    volatile uint32_t SPI_CRCPR;
    volatile uint32_t SPI_RXCRCR;
    volatile uint32_t SPI_TXCRCR;
    volatile uint32_t SPI_I2SCFGR;
    volatile uint32_t SPI_I2SPR;
}SPI_regDef_t;


 SPI_regDef_t * const SPIs[3]={(const SPI_regDef_t *)0x40013000UL , (const SPI_regDef_t *)0x40003800UL ,(const SPI_regDef_t *)0x40003C00UL,(const SPI_regDef_t *)0x40013400UL };





#endif