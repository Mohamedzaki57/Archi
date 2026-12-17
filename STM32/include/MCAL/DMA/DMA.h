#ifndef DMA_H
#define DMA_H
#include<stdint.h>
#include"./MCAL/RCC/RCC.h"
typedef enum
{
    DMA_OK,
    DMA_FAILED,
    DMA_INVALIDPARAM,
    DMA_ERROR,
    DMA_NULLPTR
} DMA_enuErrCode_t;

typedef enum
{
    DMA_PRPH_T_MEM,
    DMA_MEM_T_PRPH,
    DMA_MEM_T_MEM
} DMA_enuDataDIR_t;

typedef enum
{
    DMA_S_BYTE,
    DMA_S_HWORD,
    DMA_S_WORD
} DMA_enuDataSize_t;

typedef enum
{
    DMA_PL_LOW,
    DMA_PL_MED,
    DMA_PL_HIGH,
    DMA_PL_VHIGH

} DMA_enuPL_t;

typedef enum
{
    DMA_INCR0,
    DMA_INCR4,
    DMA_INCR8,
    DMA_INCR16

} DMA_enuBrstCFG_t;

typedef enum
{
    DMA_CH0,
    DMA_CH1,
    DMA_CH2,
    DMA_CH3,
    DMA_CH4,
    DMA_CH5,
    DMA_CH6,
    DMA_CH7

} DMA_enuChannel_t;

typedef enum
{
    DMA_Stream0,
    DMA_Stream1,
    DMA_Stream2,
    DMA_Stream3,
    DMA_Stream4,
    DMA_Stream5,
    DMA_Stream6,
    DMA_Stream7
}DMA_enuStreams_t;

typedef enum{
    DMA1,
    DMA2
}DMA_enuDMAs;

typedef enum{
    DMA_mem1,
    DMA_mem2
}DMA_enuMEMs;

typedef struct
{
    DMA_enuDataDIR_t dataDir;
    DMA_dataSize_t memDSize;
    DMA_dataSize_t prphDSize;
    DMA_enuPL_t priority;
    DMA_enuBrstCFG_t memBrst;
    DMA_enuBrstCFG_t prphBrst;
    DMA_enuMEMs mem;
    DMA_enuChannel_t ch;
    DMA_enuStreams_t stream;
    DMA_enuDMAs  DMA;
    RCC_periph DMAprph;
    RCC_buses DMAbus;
    RCC_enuClkStatus stat;
    uint16_t numDataReg;
    uint32_t mem0Add;
    uint32_t mem1Add;
    uint32_t prphAdd;


} DMA_strCFG_t;

DMA_enuErrCode_t DMA_enuInit(const DMA_strCFG_t *);
DMA_enuErrCode_t DMA_enuStartTransfer();
DMA_enuErrCode_t DMA_enuStopTransfer();
DMA_enuErrCode_t DMA_enuGetStreamState();
DMA_enuErrCode_t DMA_enuRegisterCallBack();

#endif