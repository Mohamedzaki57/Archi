#ifndef GPIO_H
#define GPIO_H
#include <stdio.h>
#include<stdint>
typedef enum{
    GPIOA,
    GPIOB,
    GPIOC,
    GPIOD, 
    GPIOE,
    GPIOH
}GPIO_port_t;

typedef enum{
    GPIO_PIN0,
    GPIO_PIN1,
    GPIO_PIN2,
    GPIO_PIN3,
    GPIO_PIN4,
    GPIO_PIN5,
    GPIO_PIN6,
    GPIO_PIN7,
    GPIO_PIN8,
    GPIO_PIN9,
    GPIO_PIN10,
    GPIO_PIN11,
    GPIO_PIN12,
    GPIO_PIN13,
    GPIO_PIN14,
    GPIO_PIN15
   
}GPIO_PIN;

typedef enum{
    GPIO_AFR0,
    GPIO_AFR1,
    GPIO_AFR2,
    GPIO_AFR3,
    GPIO_AFR4,
    GPIO_AFR5,
    GPIO_AFR6,
    GPIO_AFR7,
    GPIO_AFR8,
    GPIO_AFR9,
    GPIO_AFR10,
    GPIO_AFR11,
    GPIO_AFR12,
    GPIO_AFR13,
    GPIO_AFR14,
    GPIO_AFR15
   
}GPIO_altrntv_t;


typedef enum{
    GPIO_OK,
    GPIO_INVALIDPARAM,
    GPIO_TIMEOUT,
    GPIO_NULLPTR
}GPIO_errCode_t;

typedef enum{
    LOW_ACTIVEPIN,
    HIGH_ACTIVEPIN
}GPIO_actvStat_t;

typedef enum{
    PUSHPULL,
    OPENDRAIN
}GPIO_outType_t;

typedef enum{
    LOW_SPEED,
    MED_SPEED,
    HIGH_SPEED,
    VHIGH_SPEED
}GPIO_speedtyp_t;

typedef enum{
    NOPUPD,
    PULLUP,
    PULLDOWN,
    PUMASK
}GPIO_enuPUPD;

typedef enum{
    MODE_IN,
    MODE_OUT,
    MODE_ALTER,
    MODE_ANALOG
}GPIO_mode_t;

typedef enum{
    AFRL,
    AFRH
}GPIO_enuALTER;

typedef struct{
 GPIO_port_t   Init_port;
 GPIO_PIN  Init_pin;
 GPIO_mode_t   Init_mode;
 GPIO_speedtyp_t   Init_speed;
 GPIO_outType_t   Init_outType;
 GPIO_altrntv_t   Init_AFR;
 GPIO_enuPUPD   Init_PUPD;
}GPIO_strInit;

GPIO_errCode_t GPIO_enuPinWrite( GPIO_port_t port , GPIO_PIN pin ,GPIO_actvStat_t stat);
GPIO_errCode_t GPIO_enuPinRead( GPIO_port_t port ,  GPIO_PIN loc_pinNum ,volatile uint32_t *loc_read );
GPIO_errCode_t GPIO_enuPortWrite(GPIO_port_t port, GPIO_actvStat_t stat);
GPIO_errCode_t GPIO_enuPortRead(GPIO_port_t port, uint32_t *loc_portRead);
GPIO_errCode_t GPIO_CFGSpeed(GPIO_port_t port, GPIO_PIN pin, GPIO_speedtyp_t speed);
GPIO_errCode_t GPIO_CFGPUPD(GPIO_port_t port, GPIO_PIN pin, GPIO_enuPUPD pupd);
GPIO_errCode_t GPIO_CFGPinMode(GPIO_port_t port, GPIO_PIN pin, GPIO_mode_t mode);
GPIO_errCode_t GPIO_CFGOutType(GPIO_port_t port, GPIO_PIN pin, GPIO_outType_t type);
GPIO_errCode_t GPIO_enuCFGAltern(GPIO_port_t port, GPIO_PIN pin, GPIO_altrntv_t alter);
GPIO_errCode_t GPIO_InitPin(const GPIO_strInit * str);




#endif