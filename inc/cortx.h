/* CoRTX :: Copyright (c) 2024-2025, Neil Johnson */
#ifndef CORTX_H
#define CORTX_H

#include "ctxAPI.h"

#define CTX_QUEUE_LENGTH    ( 13 )
#define CTX_QUEUE_END       ( CTX_QUEUE_LENGTH )

typedef uint8_t CTX_QIdx;

typedef struct {
   CTX_QIdx     next;
   CTX_EvTime   evTime;
   CTX_EventId  eventId;
   CTX_TaskId   taskId;
} CTX_Event_T;

extern CTX_Task    ctx_taskTable[];
extern CTX_Event_T ctx_eventQ[];
extern CTX_QIdx    ctx_waitingQ;
extern CTX_QIdx    ctx_freeQ;

extern void        ctx_processNextEvent(void);
extern void        ctx_wait(CTX_EvTime);
extern CTX_EvTime  ctxSysDelay(CTX_EvTime);
extern void        ctxSysAbort(void);

#endif /* CORTX_H */
