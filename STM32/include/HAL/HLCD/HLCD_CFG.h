#ifndef HLCD_CFG_H
#define HLCD_CFG_H

#define RS_SHIFT 5
#define EN_SHIFT 4
#define D7_SHIFT 3
#define D6_SHIFT 2
#define D5_SHIFT 1
#define D4_SHIFT 0

typedef enum
{
    D4_LCDPIN,
    D5_LCDPIN,
    D6_LCDPIN,
    D7_LCDPIN,
    EN_LCDPIN,
    RS_LCDPIN,
    NUM_LCDPINS,
    RW_LCDPIN
} HLCD_enuCFGPINS;

#endif