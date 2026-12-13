#include "./HAL/HLCD/HLCD.h"
extern const HLCD_strPINCFG HLCD_strArrPin[NUM_LCDPINS];
static HLCD_enuINITSEQ_t InitSeq = HLCD_NoReq;
static HLCD_enuRequestType Req_SEQ = HLCD_REQ_NONE;
static HLCD_enuWRITE WRITE_STAT = HLCD_HIGHNIBBLE;
static uint8_t HLCD_isBusy = 0;
static uint8_t HLCD_currentCommand;
static uint8_t string_index = 0;
SCHED_strRunnables HLCD_strRun = {.callback = HLCD_Runnable, .cycle_time = 2, .firstDelay = 30, .priority = 3, .lastTime = 5};

clbk notify;

HLCD_enuErrCode HLCD_INIT()
{

    if (HLCD_isBusy)
        return HLCD_BUSY;
    SCHED_registerRunnable(&HLCD_strRun);
    InitSeq = HLCD_InitPins;
    Req_SEQ = HLCD_REQ_STRING;
    HLCD_isBusy = 1;
    return HLCD_OK;
}

HLCD_enuErrCode HLCD_NotifyOnMs(clbk fun)
{
    if (fun == NULL)
        return HLCD_INVALIDPARAM;

    notify = fun;

    return HLCD_OK;
}

HLCD_enuErrCode HLCD_Runnable()
{
    if (InitSeq == HLCD_InitFinish)
    {
        switch (Req_SEQ)
        {
        case HLCD_REQ_CHAR:
            HLCD_WriteChar('A');
            Req_SEQ++;

            break;
        case HLCD_REQ_CHARWAIT:
            GPIO_enuPinWrite(HLCD_strArrPin[EN_LCDPIN].port, HLCD_strArrPin[EN_LCDPIN].pin, !(HLCD_strArrPin[EN_LCDPIN].activestat));
            if (WRITE_STAT == HLCD_LOWNIBBLE)
            {
                Req_SEQ--;
            }
            else
            {
                Req_SEQ++;
            }

            break;

        case HLCD_REQ_COMMAND:

            break;

        case HLCD_REQ_STRING:
            HLCD_WriteString("zaki here");
            Req_SEQ++;
            break;
        case HLCD_REQ_STRINGWAIT:
            GPIO_enuPinWrite(HLCD_strArrPin[EN_LCDPIN].port, HLCD_strArrPin[EN_LCDPIN].pin, !(HLCD_strArrPin[EN_LCDPIN].activestat));
            if (WRITE_STAT < HLCD_STRING)
            {
                Req_SEQ--;
            }
            else
            {
                WRITE_STAT=HLCD_HIGHNIBBLE;
                Req_SEQ =HLCD_REQ_NONE;
            }

        default:
            break;
        }
    }
    else
    {
        switch (InitSeq)
        {
        case HLCD_InitPins:
            RCC_enuPeripheralCLK(GPIOBEN, CLK_ON, AHB1);
            HLCD_CFGPINs(RS_LCDPIN);
            HLCD_CFGPINs(EN_LCDPIN);
            HLCD_CFGPINs(D7_LCDPIN);
            HLCD_CFGPINs(D6_LCDPIN);
            HLCD_CFGPINs(D5_LCDPIN);
            HLCD_CFGPINs(D4_LCDPIN);

            InitSeq++;
            break;

        case HLCD_funbef:
            HLCD_WriteCommand(0X2);
            InitSeq++;
            break;

        case HLCD_funbefWait:
            GPIO_enuPinWrite(HLCD_strArrPin[EN_LCDPIN].port, HLCD_strArrPin[EN_LCDPIN].pin, !(HLCD_strArrPin[EN_LCDPIN].activestat));
            InitSeq++;
            break;

        case HLCD_funcSetH:
            HLCD_WriteCommand(0X2);
            InitSeq++;
            break;

        case HLCD_funcSetHWait:
            GPIO_enuPinWrite(HLCD_strArrPin[EN_LCDPIN].port, HLCD_strArrPin[EN_LCDPIN].pin, !(HLCD_strArrPin[EN_LCDPIN].activestat));
            InitSeq++;
            break;

        case HLCD_funSetL:
            HLCD_WriteCommand(0x8);
            InitSeq++;
            break;

        case HLCD_funSetLWait:
            GPIO_enuPinWrite(HLCD_strArrPin[EN_LCDPIN].port, HLCD_strArrPin[EN_LCDPIN].pin, !(HLCD_strArrPin[EN_LCDPIN].activestat));
            InitSeq++;
            break;
        case HLCD_DisplayH:
            HLCD_WriteCommand(0x0);
            InitSeq++;
            break;
        case HLCD_DisplayHWait:
            GPIO_enuPinWrite(HLCD_strArrPin[EN_LCDPIN].port, HLCD_strArrPin[EN_LCDPIN].pin, !(HLCD_strArrPin[EN_LCDPIN].activestat));
            InitSeq++;
            break;
        case HLCD_DisplayL:
            HLCD_WriteCommand(0xf);
            InitSeq++;
            break;
        case HLCD_DisplayLWait:
            GPIO_enuPinWrite(HLCD_strArrPin[EN_LCDPIN].port, HLCD_strArrPin[EN_LCDPIN].pin, !(HLCD_strArrPin[EN_LCDPIN].activestat));
            InitSeq++;
            break;

        case HLCD_ClearH:
            HLCD_WriteCommand(0x0);
            InitSeq++;
            break;
        case HLCD_ClearHWait:
            GPIO_enuPinWrite(HLCD_strArrPin[EN_LCDPIN].port, HLCD_strArrPin[EN_LCDPIN].pin, !(HLCD_strArrPin[EN_LCDPIN].activestat));
            InitSeq++;
            break;
        case HLCD_ClearL:
            HLCD_WriteCommand(0x1);
            InitSeq++;
            break;
        case HLCD_ClearLWait:
            GPIO_enuPinWrite(HLCD_strArrPin[EN_LCDPIN].port, HLCD_strArrPin[EN_LCDPIN].pin, !(HLCD_strArrPin[EN_LCDPIN].activestat));
            InitSeq++;
            break;
        case HLCD_EntryHMode:
            HLCD_WriteCommand(0x0);
            InitSeq++;
            break;
        case HLCD_EntryHModeWait:
            GPIO_enuPinWrite(HLCD_strArrPin[EN_LCDPIN].port, HLCD_strArrPin[EN_LCDPIN].pin, !(HLCD_strArrPin[EN_LCDPIN].activestat));
            InitSeq++;
            break;
        case HLCD_EntryLMode:
            HLCD_WriteCommand(0x6);
            InitSeq++;
            break;
        case HLCD_EntryLModeWait:
            GPIO_enuPinWrite(HLCD_strArrPin[EN_LCDPIN].port, HLCD_strArrPin[EN_LCDPIN].pin, !(HLCD_strArrPin[EN_LCDPIN].activestat));
            InitSeq++;
            break;
        default:
            break;
        }
    }

    return HLCD_OK;
}

HLCD_enuErrCode HLCD_WriteChar(uint8_t c)
{
    uint8_t loc_nibble = 0;
    GPIO_enuPinWrite(HLCD_strArrPin[RS_LCDPIN].port, HLCD_strArrPin[RS_LCDPIN].pin, HLCD_strArrPin[RS_LCDPIN].activestat);
    if (WRITE_STAT == HLCD_HIGHNIBBLE)
    {
        loc_nibble = (c >> 4) & 0xF;
        for (HLCD_enuCFGPINS i = D4_LCDPIN; i <= D7_LCDPIN; i++)
        {
            if (loc_nibble & (1U << i))
            {
                GPIO_enuPinWrite(HLCD_strArrPin[i].port, HLCD_strArrPin[i].pin, HLCD_strArrPin[i].activestat);
            }
            else
            {
                GPIO_enuPinWrite(HLCD_strArrPin[i].port, HLCD_strArrPin[i].pin, !(HLCD_strArrPin[i].activestat));
            }
        }
        WRITE_STAT++;
    }
    else if (WRITE_STAT == HLCD_LOWNIBBLE)
    {
        loc_nibble = c & 0x0FU;
        for (HLCD_enuCFGPINS i = D4_LCDPIN; i <= D7_LCDPIN; i++)
        {
            if (loc_nibble & (1U << i))
            {
                GPIO_enuPinWrite(HLCD_strArrPin[i].port, HLCD_strArrPin[i].pin, HLCD_strArrPin[i].activestat);
            }
            else
            {
                GPIO_enuPinWrite(HLCD_strArrPin[i].port, HLCD_strArrPin[i].pin, !(HLCD_strArrPin[i].activestat));
            }
        }
        WRITE_STAT++;
    }

    GPIO_enuPinWrite(HLCD_strArrPin[EN_LCDPIN].port, HLCD_strArrPin[EN_LCDPIN].pin, HLCD_strArrPin[EN_LCDPIN].activestat);

    return HLCD_OK;
}

HLCD_enuErrCode HLCD_WriteCommand(const uint8_t cpy_command)
{
    if (InitSeq == HLCD_NoReq)
        return HLCD_NOT_INITIALIZED;

    GPIO_enuPinWrite(HLCD_strArrPin[RS_LCDPIN].port, HLCD_strArrPin[RS_LCDPIN].pin, !(HLCD_strArrPin[RS_LCDPIN].activestat));

    for (HLCD_enuCFGPINS i = D4_LCDPIN; i <= D7_LCDPIN; i++)
    {
        if (cpy_command & (1U << i))
        {
            GPIO_enuPinWrite(HLCD_strArrPin[i].port, HLCD_strArrPin[i].pin, !(HLCD_strArrPin[i].activestat));
            GPIO_enuPinWrite(HLCD_strArrPin[i].port, HLCD_strArrPin[i].pin, HLCD_strArrPin[i].activestat);
        }
        else
        {
            GPIO_enuPinWrite(HLCD_strArrPin[i].port, HLCD_strArrPin[i].pin, !(HLCD_strArrPin[i].activestat));
        }
    }

    GPIO_enuPinWrite(HLCD_strArrPin[EN_LCDPIN].port, HLCD_strArrPin[EN_LCDPIN].pin, HLCD_strArrPin[EN_LCDPIN].activestat);
    return HLCD_OK;
}

HLCD_enuErrCode HLCD_CFGPINs(HLCD_enuCFGPINS lcdPin)
{
    GPIO_CFGPinMode(HLCD_strArrPin[lcdPin].port, HLCD_strArrPin[lcdPin].pin, MODE_OUT);
    GPIO_CFGOutType(HLCD_strArrPin[lcdPin].port, HLCD_strArrPin[lcdPin].pin, HLCD_strArrPin[lcdPin].outtype);
    GPIO_CFGSpeed(HLCD_strArrPin[lcdPin].port, HLCD_strArrPin[lcdPin].pin, HLCD_strArrPin[lcdPin].speed);
    return HLCD_OK;
}

HLCD_enuErrCode HLCD_WriteString(uint8_t *cby_string)
{
    if (cby_string == NULL)
        return HLCD_FAILED;

    HLCD_WriteChar(cby_string[string_index]);

    if (WRITE_STAT == HLCD_STRING)
    {
        WRITE_STAT = HLCD_HIGHNIBBLE;
        string_index++;
    }

    if (cby_string[string_index] == '\0')
    {
        string_index = 0;
        WRITE_STAT = HLCD_STRING;
    }
}