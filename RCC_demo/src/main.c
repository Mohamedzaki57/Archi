#include <stdio.h>
#include <stdint.h>

#include "./MCAL/RCC/RCC.h"
#include "./HAL/HLCD/HLCD.h"

#include "./MCAL/RCC/RCC_CNFG.h"
#include "./MCAL/GPIO/GPIO.h"
#include "./MCAL/STK/STK.h"

#include "./HAL/HLED/HLED_CNF.h"
#include "./HAL/HLED/HLED.h"
#include "./APP/SCHED/SCHED.h"
#include "./HAL/HSWITCH/HSWITCH.h"

void toggle(void)
{
  HLED_enucgLEDTOG(firstLED);
}
void toggle2(void)
{
  HLED_enucgLEDTOG(secondLED);
}

void hswi(void)
{
  HSWITCH_Init(SWITCH_S1);
  HSWITCH_enuRunnabl(toggle2);
}
SCHED_strRunnables hled = {.callback = toggle, .cycle_time = 1000, .firstDelay = 2000, .priority = 0, .lastTime = 5};
SCHED_strRunnables swi = {.callback = hswi, .cycle_time = 10, .firstDelay = 0, .priority = 1, .lastTime = 5};

int main(void)
{

  RCC_enuPeripheralCLK(GPIOCEN, CLK_ON, AHB1);
  RCC_enuPeripheralCLK(GPIOBEN, CLK_ON, AHB1);
  RCC_enuPeripheralCLK(GPIOAEN, CLK_ON, AHB1);

  SCHED_init();
  HLCD_INIT();
  // SCHED_registerRunnable(&hled);
  // SCHED_registerRunnable(&swi);

  SCHED_Start();
}