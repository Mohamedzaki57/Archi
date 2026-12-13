#ifndef HSWITCH_H
#define HSWITCH_H
#include "./MCAL/GPIO/GPIO.h"
#include "./HAL/HSWITCH/HSWITCH_CFG.h"
#define MXSWITCH 100
typedef void (*cbf) (void);
typedef enum
{
    HSWITCH_OK,
    HSWITCh_FAILED,
    HSWITCH_INVALIDPARAM,
    HSWITCH_PRESSED,
    HSWITCH_RELEASE
} HSWITCH_enuErrCode;

typedef enum
{

    RELEASE,
    PRESSED,
    UNDEFINE,
    PREPRESSED,
    PRERELEASE

} HSWItCH_enuStats;

typedef struct
{
    GPIO_port_t port;
    GPIO_PIN pin;
    GPIO_enuPUPD pupd;
    GPIO_actvStat_t activStat;

} HSWITCH_strSwitches;

typedef struct
{
    HSWItCH_enuStats current;
    HSWItCH_enuStats prev;
    uint8_t debounceCounter;
    HSWItCH_enuStats stableState;
} HSWITCH_strSwitRuntime;

HSWITCH_enuErrCode HSWITCH_Init(HSWITCH_enuSwitches loc_switch);
HSWITCH_enuErrCode HSWITCH_enuReadStat(HSWITCH_strSwitches curSwitch, HSWItCH_enuStats *curStat);
void HSWITCH_enuRunnabl(cbf);

#endif