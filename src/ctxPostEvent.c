/* CoRTX :: Copyright (c) 2024-2025, Neil Johnson */
#include "cortx.h"

bool ctxPostEvent(CTX_TaskId  taskId,
                  CTX_EventId eventId,
                  CTX_EvTime  evTime)
{
   CTX_QIdx ev = ctx_freeQ;

   if (ev == CTX_QUEUE_END)
      return false;
   ctx_freeQ = ctx_eventQ[ev].next;
   ctx_eventQ[ev].taskId  = taskId;
   ctx_eventQ[ev].eventId = eventId;

   if (ctx_waitingQ == CTX_QUEUE_END
   ||  evTime < ctx_eventQ[ctx_waitingQ].evTime)
   {
      ctx_eventQ[ev].next   = ctx_waitingQ;
      ctx_eventQ[ev].evTime = evTime;
      ctx_waitingQ          = ev;
   }
   else
   {
      CTX_QIdx idx  = ctx_waitingQ;
      CTX_QIdx next = ctx_eventQ[idx].next;   
      while(1)
      {
         evTime -= ctx_eventQ[idx].evTime;
         if (next == CTX_QUEUE_END
         ||  evTime < ctx_eventQ[next].evTime)
         {
            ctx_eventQ[ev].next   = next;
            ctx_eventQ[ev].evTime = evTime;
            ctx_eventQ[idx].next  = ev;
            break;
         }
         idx  = ctx_eventQ[idx].next;
         next = ctx_eventQ[idx].next;
      }
   }
   if (ctx_eventQ[ev].next != CTX_QUEUE_END)
      ctx_eventQ[ctx_eventQ[ev].next].evTime -= evTime;
   return true;
}
