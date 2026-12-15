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
   /* Posting to a task that does not exist is a programming error.  It would
    * later make the scheduler jump through a bad task table entry, so stop
    * here, before the queue is touched.  Define CTX_NO_CHECKS to omit. */
   if (taskId >= CTX_TASKID_LIST_END)
      ctxSysAbort();
#endif

   if (slot == CTX_QUEUE_END)
      return false;

   /* Find the insertion point: skip every event due at or before this one
    * (so equal times stay first-in, first-out), turning evTime into a delta
    * from the last event passed. */
   while (*link != CTX_QUEUE_END && evTime >= ctx_eventQ[*link].evTime)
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

   /* The event after us is now measured from us instead of from our
    * predecessor. */
   if (ev->next != CTX_QUEUE_END)
      ctx_eventQ[ev->next].evTime -= evTime;

   return true;
}
