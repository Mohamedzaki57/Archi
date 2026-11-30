#include"./HAL/HLED/HLED_CNF.h"
#include "./HAL/HLED/HLED.h"
#include "./MCAL/GPIO/GPIO.h"

const HLED_strcfg HLED_strArr[NUMEROFLED] ={
    [firstLED]={ 
        .port=GPIOC,
        .pin=GPIO_PIN13,
        .speed=LOW_SPEED,
        .outtype=PUSHPULL,
        .activestat=LOW_ACTIVEPIN
    },
    [secondLED]={ 
        .port=GPIOA,
        .pin=GPIO_PIN0,
        .speed=LOW_SPEED,
        .outtype=PUSHPULL,
        .activestat=HIGH_ACTIVEPIN
    },
       [thirdLED]={ 
        .port=GPIOA,
        .pin=GPIO_PIN1,
        .speed=LOW_SPEED,
        .outtype=PUSHPULL,
        .activestat=HIGH_ACTIVEPIN
    },
       [fourthLED]={ 
        .port=GPIOA,
        .pin=GPIO_PIN2,
        .speed=LOW_SPEED,
        .outtype=PUSHPULL,
        .activestat=HIGH_ACTIVEPIN
    },
       [fifthLED]={ 
        .port=GPIOA,
        .pin=GPIO_PIN3,
        .speed=LOW_SPEED,
        .outtype=PUSHPULL,
        .activestat=HIGH_ACTIVEPIN
    }
};