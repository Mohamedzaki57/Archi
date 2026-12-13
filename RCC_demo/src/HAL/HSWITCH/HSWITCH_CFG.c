#include "./HAL/HSWITCH/HSWITCH.h"
#include "./HAL/HSWITCH/HSWITCH_CFG.h"
#include "./MCAL/GPIO/GPIO.h"

const HSWITCH_strSwitches HSWITCH_strArr[SWITCH_nums]={
 [SWITCH_S1]={
    .port=GPIOB,
    .pin=GPIO_PIN12,
    .pupd=PULLDOWN,
    .activStat=HIGH_ACTIVEPIN

 },
 [SWITCH_S2]={
    .port=GPIOB,
    .pin=GPIO_PIN13,
    .pupd=PULLDOWN,
    .activStat=HIGH_ACTIVEPIN

 },
  [SWITCH_S3]={
    .port=GPIOB,
    .pin=GPIO_PIN14,
    .pupd=PULLDOWN,
    .activStat=HIGH_ACTIVEPIN

 }

};


//    GPIO_port_t port;
//     GPIO_PINpin;
//     GPIO_enuPUPD pupd;
//     GPIO_actvStat_t activStat;
//     GPIO_actvStat_t curStat;
//     GPIO_actvStat_t prevStat;