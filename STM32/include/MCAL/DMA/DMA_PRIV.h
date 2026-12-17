#ifndef DMA_PRIV_H
#define DMA_PRIV_H
#include<stdint.h>
//////////////registers////////////////////

//////////////DMA_LISR & DMA_HISR//////////
#define TCIF0 5
#define TCIF1 11
#define TCIF2 21
#define TCIF3 27
#define HTIF0 4
#define HTIF1 10
#define HTIF2 20
#define HTIF3 26
#define TEIF0 3
#define TEIF1 9
#define TEIF2 19
#define TEIF3 25
#define DMEIF0 2
#define DMEIF1 8
#define DMEIF2 18
#define DMEIF3 24
#define FEIF0 0
#define FEIF1 6
#define FEIF2 16
#define FEIF3 22
//////////////DMA_LIFCR & DMA_HIFCR/////////
#define CTCIF0 5
#define CTCIF1 11
#define CTCIF2 21
#define CTCIF3 27
#define CHTIF0 4
#define CHTIF1 10
#define CHTIF2 20
#define CHTIF3 26
#define CTEIF0 3
#define CTEIF1 9
#define CTEIF2 19
#define CTEIF3 25
#define CDMEIF0 2
#define CDMEIF1 8
#define CDMEIF2 18
#define CDMEIF3 24
#define CFEIF0 0
#define CFEIF1 6
#define CFEIF2 16
#define CFEIF3 22
////////////////////DMA_SxCR//////////////////
#define CHSEL 25
#define MBURST 23
#define PBURST 21
#define CT 19
#define DBM 18
#define PL 16
#define PINCOS 15
#define MSIZE 13
#define PSIZE 11
#define MINC 10
#define PINC 9
#define CIRC 8
#define DIR 6
#define PFCTRL 5
#define TCIE 4
#define HTIE 3
#define TEIE 2
#define DMEIE 1
#define EN 0
/////////////////DMA_SxNDTR//////////////////
#define NDT 0
/////////////////DMA_SxPAR///////////////////
#define PAR 0
/////////////////DMA_SxM0AR//////////////////
#define M0A 0
/////////////////DMA_SxM1AR//////////////////
#define M1A 0
/////////////////DMA_SxFCR///////////////////
#define FEIE 7
#define FS 3
#define DMDIS 2
#define FTH 0
///////////////////NEEDED////////////////////
#define REGDIFF 24
#define HIFCR_s 4
#define IFCR_MSK 0x410041U


typedef struct{
    volatile uint32_t DMA_LISR;
    volatile uint32_t DMA_HISR;
    volatile uint32_t DMA_LIFCR;
    volatile uint32_t DMA_HIFCR;
    volatile uint32_t DMA_SxCR;
    volatile uint32_t DMA_SxNDTR;
    volatile uint32_t DMA_SxPAR;
    volatile uint32_t DMA_SxM0AR;
    volatile uint32_t DMA_SxM1AR;
    volatile uint32_t DMA_SxFCR;

}DMA_strREGs;

  DMA_strREGs *const DMAx[2]={(DMA_strREGs *)0x40026000 , (DMA_strREGs *)0x40026400};














#endif
