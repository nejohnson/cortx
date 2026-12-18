/* CoRTX :: Copyright (c) 2024-2025, Neil Johnson */
#include "cortx.h"

bool ctxPostEvent(CTX_TaskId  taskId,
                  CTX_EventId eventId,
                  CTX_EvTime  evTime)
{
   CTX_QIdx     slot = ctx_freeQ;
   CTX_QIdx    *link = &ctx_waitingQ;
   CTX_Event_T *ev;

#ifndef CTX_NO_CHECKS
   if (taskId >= CTX_TASKID_LIST_END)
      ctxSysAbort();
#endif

   if (slot == CTX_QUEUE_END)
      return false;

   while (*link != CTX_QUEUE_END &&
          evTime >= ctx_eventQ[*link].evTime)
   {
      evTime -= ctx_eventQ[*link].evTime;
      link    = &ctx_eventQ[*link].next;
   }

   ev        = &ctx_eventQ[slot];
   ctx_freeQ = ev->next;

   ev->taskId  = taskId;
   ev->eventId = eventId;
   ev->evTime  = evTime;
   ev->next    = *link;
   *link       = slot;

   if (ev->next != CTX_QUEUE_END)
      ctx_eventQ[ev->next].evTime -= evTime;

   return true;
}
