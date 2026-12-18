/* CoRTX :: Copyright (c) 2024-2025, Neil Johnson */
#include "cortx.h"

void ctxInit(void)
{
   ctx_waitingQ = CTX_QUEUE_END;
   ctx_freeQ    = 0;

   for (CTX_QIdx i = 0; i < CTX_QUEUE_LENGTH; i++)
      ctx_eventQ[i].next = (i + 1 < CTX_QUEUE_LENGTH) ?
                               i + 1 : CTX_QUEUE_END;
    
   for (uint8_t i = 0; i != CTX_TASKID_LIST_END; i++)
      (ctx_taskTable[i])(CTX_EV_INIT);
}
