#include <stdio.h>
#include "FreeRTOS.h"
#include "task.h"

/* Called when configASSERT fails */
void vAssertCalled(const char *file, int line) {
  printf("ASSERT: %s:%d\r\n", file, line);
  /* Trap here for debug */
  taskENTER_CRITICAL();
  for (;;) { __NOP(); }
}

/* Stack overflow hook (configCHECK_FOR_STACK_OVERFLOW=2) */
void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName) {
  (void)xTask;
  printf("Stack overflow in task: %s\r\n", pcTaskName);
  /* Trap for debug */
  taskENTER_CRITICAL();
  for (;;) { __NOP(); }
}
