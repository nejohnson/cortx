#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

#include "ctxAPI.h"

CTX_EvTime ctxSysDelay(CTX_EvTime t)
{
   (void)t;
   sleep (1);
   return 1;
}

void ctxSysAbort(void)
{
   printf("!! SYSTEM ABORTING !!\n");
   exit(1);
}

/* A failed post means the queue is full and an event has been lost.  In this
 * example that is fatal, because the Button task is a chain of self-posted
 * events and one lost event would silently stop it forever. */
static void post(CTX_TaskId task, CTX_EventId ev, CTX_EvTime delay)
{
   if (!ctxPostEvent(task, ev, delay))
   {
      printf("!! EVENT QUEUE FULL !!\n");
      ctxSysAbort();
   }
}

void Button_Task(CTX_EventId id)
{
   switch (id)
   {
case CTX_EV_INIT:
      printf("%s: INIT\n", __func__);
      post(Button_Task_ID, 1, 1);
      break;
      
case 1:
      printf("%s: TICK\n", __func__);
      post(Button_Task_ID, 2, 1);
      break;

case 2:
      printf("%s: TOCK\n", __func__);
      post(Button_Task_ID, 1, 1);
      post(UI_Task_ID, 1, CTX_EV_IMMEDIATE);
      break;
   }
}

void UI_Task(CTX_EventId id)
{
   switch (id)
   {
case CTX_EV_INIT:
      printf("%s: INIT\n", __func__);
      break;
      
case 1:
      printf("%s: BOOP\n", __func__);
      break;
   }
}

void Display_Task(CTX_EventId id) { (void)id; }
void Serial_Task(CTX_EventId id)  { (void)id; }

int main(void)
{
   ctxInit();
   ctxRun();   

   return 0;
}
