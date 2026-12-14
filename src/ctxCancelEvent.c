/* CoRTX :: Copyright (c) 2024-2025, Neil Johnson */
#include "cortx.h"

bool ctxCancelEvent(CTX_TaskId  taskId,
                    CTX_EventId eventId)
{
   CTX_QIdx *link = &_ctxWaitingQ;

   while (*link != CTX_QUEUE_END)
   {
      CTX_QIdx     idx = *link;
      CTX_Event_T *ev  = &_ctxEventQ[idx];

      if (ev->taskId == taskId && ev->eventId == eventId)
      {
         *link = ev->next;                      /* unlink */
         if (ev->next != CTX_QUEUE_END)         /* successor inherits delta */
            _ctxEventQ[ev->next].evTime += ev->evTime;
         ev->next  = _ctxFreeQ;                 /* return to free list */
         _ctxFreeQ = idx;
         return true;
      }
      link = &ev->next;
   }
   return false;
}
