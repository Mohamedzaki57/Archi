#ifndef HLCD_H
#define HLCD_H
#include "./APP/SCHED/SCHED.h"
#include "./MCAL/GPIO/GPIO.h"
#include "./MCAL/RCC/RCC.h"
#include "./HAL/HLCD/HLCD_CFG.h"
#include <stdint.h>
#define HLCD_GETHNIBBLE(byte)((byte>>4) & 0xf)
#define HLCD_GETLNIBBLE(byte)((byte) & 0xf)

typedef void (*clbk)(void);

typedef enum
{
    HLCD_NoReq,
    HLCD_InitPins,
    HLCD_funbef,
    HLCD_funbefWait,
    HLCD_funcSetH,
    HLCD_funcSetHWait,
    HLCD_funSetL,
    HLCD_funSetLWait,
    HLCD_DisplayH,
    HLCD_DisplayHWait,
    HLCD_DisplayL,
    HLCD_DisplayLWait,
    HLCD_ClearH,
    HLCD_ClearHWait,
    HLCD_ClearL,
    HLCD_ClearLWait,
    HLCD_EntryHMode,
    HLCD_EntryHModeWait,
    HLCD_EntryLMode,
    HLCD_EntryLModeWait,

    HLCD_InitFinish
} HLCD_enuINITSEQ_t;

typedef enum
{
    HLCD_REQ_NONE,
    HLCD_REQ_CHAR,
    HLCD_REQ_CHARWAIT,
    HLCD_REQ_STRING,
    HLCD_REQ_STRINGWAIT,
    HLCD_REQ_COMMAND,
    HLCD_REQ_COMMANDWAIT,
    HLCD_REQ_DATA

} HLCD_enuRequestType;

typedef enum
{
    HLCD_NOT_INITIALIZED,
    HLCD_OK,
    HLCD_FAILED,
    HLCD_INVALIDPARAM,
    HLCD_BUSY
} HLCD_enuErrCode;

typedef enum{
    HLCD_HIGHNIBBLE,
    HLCD_LOWNIBBLE,
    HLCD_STRING
}HLCD_enuWRITE;
typedef struct
{
    GPIO_port_t port;
    GPIO_PIN pin;
    GPIO_speedtyp_t speed;
    GPIO_outType_t outtype;
    GPIO_actvStat_t activestat;
} HLCD_strPINCFG;


HLCD_enuErrCode HLCD_INIT();
HLCD_enuErrCode HLCD_NotifyOnMs(clbk);
HLCD_enuErrCode HLCD_Runnable();
HLCD_enuErrCode HLCD_WriteString(uint8_t*);
HLCD_enuErrCode HLCD_WriteCommand(uint8_t);
HLCD_enuErrCode HLCD_WriteChar(uint8_t);
HLCD_enuErrCode HLCD_CFGPINs(HLCD_enuCFGPINS);
#endif