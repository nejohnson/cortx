/* CoRTX :: Copyright (c) 2024-2025, Neil Johnson */
#include "cortx.h"

void _ctxProcessNextEvent(void)
{
   CTX_EventId eventId;
   CTX_TaskId  taskId;
   CTX_EvTime  evTime;

   if (_ctxWaitingQ == CTX_QUEUE_END)
   {
      _ctxSysAbort();
      return;
   }

   evTime = _ctxEventQ[_ctxWaitingQ].evTime;
   if (evTime)
      _ctxWait(evTime);

   eventId = _ctxEventQ[_ctxWaitingQ].eventId;
   taskId  = _ctxEventQ[_ctxWaitingQ].taskId;

   /* Pop the head.  Its wait has already elapsed, so unlike a cancel the
    * successor's delta must not absorb it. */
   {
      CTX_QIdx head = _ctxWaitingQ;
      _ctxWaitingQ          = _ctxEventQ[head].next;
      _ctxEventQ[head].next = _ctxFreeQ;
      _ctxFreeQ             = head;
   }

   (_ctxTaskTable[taskId])(eventId);
}
