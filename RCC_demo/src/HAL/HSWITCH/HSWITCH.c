
#include "./HAL/HSWITCH/HSWITCH.h"
#include "./HAL/HLED/HLED.h"
extern const HSWITCH_strSwitches HSWITCH_strArr[SWITCH_nums];
static HSWITCH_strSwitRuntime HSWITCH_strRuntime[SWITCH_nums];


HSWITCH_enuErrCode HSWITCH_Init(HSWITCH_enuSwitches loc_switch)
{

    if ((uint8_t)loc_switch >= SWITCH_nums)
        return HSWITCH_INVALIDPARAM;

    if (GPIO_CFGPinMode(HSWITCH_strArr[loc_switch].port, HSWITCH_strArr[loc_switch].pin, MODE_IN) != GPIO_OK)
        return HSWITCh_FAILED;
    if (GPIO_CFGPUPD(HSWITCH_strArr[loc_switch].port, HSWITCH_strArr[loc_switch].pin, HSWITCH_strArr[loc_switch].pupd) != GPIO_OK)
        return HSWITCh_FAILED;
    

    HSWITCH_strRuntime[loc_switch].current = RELEASE;
    HSWITCH_strRuntime[loc_switch].prev = RELEASE;
    HSWITCH_strRuntime[loc_switch].stableState = RELEASE;
    HSWITCH_strRuntime[loc_switch].debounceCounter = 0;

    return HSWITCH_OK;
}

HSWITCH_enuErrCode HSWITCH_enuReadStat(HSWITCH_strSwitches curSwitch, HSWItCH_enuStats *curStat)
{

    if (curStat == NULL)
        return HSWITCH_INVALIDPARAM;

    GPIO_actvStat_t pinLevel;

    if (GPIO_enuPinRead(curSwitch.pin, curSwitch.port, &pinLevel) != GPIO_OK)
        return HSWITCh_FAILED;

    *curStat = (pinLevel == curSwitch.activStat) ? PRESSED : RELEASE;
    return HSWITCH_OK;
}

void HSWITCH_enuRunnabl(cbf cb)
{

    for (uint8_t i = 0; i < SWITCH_nums; i++)
    {

        if (HSWITCH_enuReadStat(HSWITCH_strArr[i], &HSWITCH_strRuntime[i].current) == HSWITCh_FAILED)
            break;

        if (HSWITCH_strRuntime[i].current == HSWITCH_strRuntime[i].prev)
        {
            HSWITCH_strRuntime[i].debounceCounter++;
        }
        else
        {
            HSWITCH_strRuntime[i].prev = HSWITCH_strRuntime[i].current;
            HSWITCH_strRuntime[i].debounceCounter = 1;
        }

        if (HSWITCH_strRuntime[i].debounceCounter >= 5)
        {

            if (HSWITCH_strRuntime[i].stableState !=HSWITCH_strRuntime[i].current)  
            {
                HSWITCH_strRuntime[i].stableState =HSWITCH_strRuntime[i].current;
                if (HSWITCH_strRuntime[i].stableState == PRESSED)
                {
                  if(cb!=NULL) cb();
            }
        }
    }
}
}