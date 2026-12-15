/* CoRTX :: Copyright (c) 2024-2025, Neil Johnson */
#include "cortx.h"

bool ctxCancelEvent(CTX_TaskId  taskId,
                    CTX_EventId eventId)
{
   CTX_QIdx *link = &ctx_waitingQ;

   while (*link != CTX_QUEUE_END)
   {
      CTX_QIdx     idx = *link;
      CTX_Event_T *ev  = &ctx_eventQ[idx];

      if (ev->taskId == taskId && ev->eventId == eventId)
      {
         *link = ev->next;                      /* unlink */
         if (ev->next != CTX_QUEUE_END)         /* successor inherits delta */
            ctx_eventQ[ev->next].evTime += ev->evTime;
         ev->next  = ctx_freeQ;                 /* return to free list */
         ctx_freeQ = idx;
         return true;
      }
      link = &ev->next;
   }
   return false;
}
