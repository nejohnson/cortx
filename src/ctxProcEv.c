/* CoRTX :: Copyright (c) 2024-2025, Neil Johnson */
#include "cortx.h"

void ctx_processNextEvent(void)
{
   CTX_EventId eventId;
   CTX_TaskId  taskId;
   CTX_EvTime  evTime;

   if (ctx_waitingQ == CTX_QUEUE_END)
   {
      ctxSysAbort();                /* does not return */
   }

   evTime = ctx_eventQ[ctx_waitingQ].evTime;
   if (evTime)
      ctx_wait(evTime);

   eventId = ctx_eventQ[ctx_waitingQ].eventId;
   taskId  = ctx_eventQ[ctx_waitingQ].taskId;

   /* Pop the head.  Its wait has already elapsed, so unlike a cancel the
    * successor's delta must not absorb it. */
   {
      CTX_QIdx head = ctx_waitingQ;
      ctx_waitingQ          = ctx_eventQ[head].next;
      ctx_eventQ[head].next = ctx_freeQ;
      ctx_freeQ             = head;
   }

   (ctx_taskTable[taskId])(eventId);
}
