#ifndef HLED_L
#define HLED_L
#include "./MCAL/GPIO/GPIO.h"
#include "./HAL/HLED/HLED_CNF.h"

typedef struct{

GPIO_port_t port;
GPIO_PIN pin;
GPIO_speedtyp_t speed;
GPIO_outType_t outtype;
GPIO_actvStat_t activestat;
 
}HLED_strcfg;

typedef enum{
    HLED_OK,
    HLED_INVALIDPARAM,
    HLED_NULLPTR
}HLED_enuErrorCode;

HLED_enuErrorCode HLED_enucgLEDOn(HLED_LEDS  led);
HLED_enuErrorCode HLED_enucgLEDOFF(HLED_LEDS  led);
HLED_enuErrorCode HLED_enucgLEDTOG(HLED_LEDS  led);


#endif