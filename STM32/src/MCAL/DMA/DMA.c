#include"./MCAL/DMA/DMA.h"
#include"./MCAL/DMA/DMA_CFG.h"
#include"./MCAL/DMA/DMA_PRIV.h"
#include"./BIT_MATH.h"

DMA_enuErrCode_t DMA_enuInit(const DMA_strCFG_t* cpy_CFG){

    if(!cpy_DMA_strCFG ) return DMA_NULLPTR;
    //////////////////rcc config/////////////////
    if(RCC_enuPeripheralCLK(cpy_CFG->DMAprph,CLK_ON,cpy_CFG->DMAbus) !=RCC_OK) return DMA_ERROR;

    //////////////////HELPERS////////////////////
    uint32_t loc_streamOffst = cpy_CFG->stream * REGDIFF;
    ////////////////DMA_SxCR CFG/////////////////
    CLRREG(DMAx[cpy_CFG->DMA]->DMA_SxCR + loc_streamOffst );
    SETMSK(DMAx[cpy_CFG->DMA]->DMA_SxCR + loc_streamOffst ,CHSEL,cpy_CFG->ch);
    SETMSK(DMAx[cpy_CFG->DMA]->DMA_SxCR + loc_streamOffst ,MBURST,cpy_CFG->memBrst);
    SETMSK(DMAx[cpy_CFG->DMA]->DMA_SxCR + loc_streamOffst ,PBURST,cpy_CFG->prphBrst);
    SETMSK(DMAx[cpy_CFG->DMA]->DMA_SxCR + loc_streamOffst ,CT,cpy_CFG->mem);
    SETMSK(DMAx[cpy_CFG->DMA]->DMA_SxCR + loc_streamOffst ,PL,cpy_CFG->priority);
    SETMSK(DMAx[cpy_CFG->DMA]->DMA_SxCR + loc_streamOffst ,MSIZE,cpy_CFG->memDSize);
    SETMSK(DMAx[cpy_CFG->DMA]->DMA_SxCR + loc_streamOffst ,PSIZE,cpy_CFG->prphDSize);
    SETMSK(DMAx[cpy_CFG->DMA]->DMA_SxCR + loc_streamOffst ,DIR,cpy_CFG->dataDir);
    /////interrupt//////
    if(cpy_CFG->stream >= HIFCR_s)
      SETMSK(DMAx[cpy_CFG->DMA]->DMA_HIFCR + loc_streamOffst ,(cpy_CFG->stream-HIFCR_s) , IFCR_MSK);
    else
      SETMSK(DMAx[cpy_CFG->DMA]->DMA_LIFCR + loc_streamOffst ,(cpy_CFG->stream) , IFCR_MSK);

    SETBIT(DMAx[cpy_CFG->DMA]->DMA_SxCR + loc_streamOffst ,TCIE);
    SETBIT(DMAx[cpy_CFG->DMA]->DMA_SxCR + loc_streamOffst ,TEIE);
    SETBIT(DMAx[cpy_CFG->DMA]->DMA_SxCR + loc_streamOffst ,DMEIE);
    ///////////////////////addresses////////////////////////////////
    if(cpy_CFG->mem)
       SETREGV(DMAx[cpy_CFG->DMA]->DMA_SxM1AR + loc_streamOffst , cpy_CFG->mem1Add);
    SETREGV(DMAx[cpy_CFG->DMA]->DMA_SxM0AR + loc_streamOffst , cpy_CFG->mem0Add);
    SETREGV(DMAx[cpy_CFG->DMA]->DMA_SxPAR + loc_streamOffst , cpy_CFG->prphAdd);
    ///////////////////////////final step///////////////////////////
    SETBIT(DMAx[cpy_CFG->DMA]->DMA_SxCR + loc_streamOffst , EN);
    

   return DMA_OK;
   
}