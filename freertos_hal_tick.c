/* Integrate STM32 HAL timebase with CMSIS-RTOS2 FreeRTOS
 * Ensures HAL_Delay and HAL_GetTick work correctly after the RTOS starts.
 */

#include "stm32f4xx_hal.h"
#include "cmsis_os2.h"

/* uwTick is maintained by HAL before the scheduler starts */
extern __IO uint32_t uwTick;

uint32_t HAL_GetTick(void) {
  /* When the RTOS is running, use the RTOS tick counter */
  if (osKernelGetState() == osKernelRunning) {
    return (uint32_t)osKernelGetTickCount();
  }
  /* Before the RTOS starts, fall back to the HAL tick */
  return uwTick;
}
