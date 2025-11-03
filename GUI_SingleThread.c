
#include "cmsis_os2.h"
#include "GUI.h"
#include "DIALOG.h"
#include <stdio.h>
#include "FreeRTOS.h"
#include "task.h"

extern WM_HWIN CreateLogViewer(void);
/*----------------------------------------------------------------------------
 *      GUIThread: GUI Thread for Single-Task Execution Model
 *---------------------------------------------------------------------------*/


static void         GUIThread (void *argument);         /* thread function */
static osThreadId_t GUIThread_tid;                      /* thread id */


int Init_GUIThread (void) {

  GUIThread_tid = osThreadNew(GUIThread, NULL, NULL);
  if (GUIThread_tid == NULL) {
    return(-1);
  }

  return(0);
}

__NO_RETURN static void GUIThread (void *argument) {
  (void)argument;

  printf("GUI thread: starting\r\n");
  GUI_Init();           /* Initialize the Graphics Component */
	//GUI_DispString("Hello World!");
	WM_HWIN hWin = CreateLogViewer();

  /* Add GUI setup code here */

  /* Diagnostic: print available stack for this task */
  {
    UBaseType_t hw = uxTaskGetStackHighWaterMark(NULL);
    printf("GUI stack high watermark (words): %lu\r\n", (unsigned long)hw);
  }

  while (1) {
    
    /* All GUI related activities might only be called from here */
		GUI_TOUCH_Exec();
    GUI_Exec();         /* Execute all GUI jobs ... Return 0 if nothing was done. */
    GUI_X_ExecIdle();   /* Nothing left to do for the moment ... Idle processing */
  }
}
