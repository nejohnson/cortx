/* CoRTX :: Copyright (c) 2024-2025, Neil Johnson */
#ifndef CORTX_H
#define CORTX_H

#include "ctxAPI.h"

/* Number of event slots.  Override at build time (e.g. -DCTX_QUEUE_LENGTH=32);
 * the same value must be used for every CoRTX source file. */
#ifndef CTX_QUEUE_LENGTH
#define CTX_QUEUE_LENGTH    ( 13 )
#endif

typedef uint8_t CTX_QIdx;

/* "No event" link value.  Deliberately not a valid slot index, so a stray
 * dereference lands far outside the array instead of one past its end. */
#define CTX_QUEUE_END       ( (CTX_QIdx)0xFF )

#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
_Static_assert(CTX_QUEUE_LENGTH >= 1 && CTX_QUEUE_LENGTH < 0xFF,
               "CTX_QUEUE_LENGTH must be in the range 1..254");
#else
typedef char ctx_queueLengthCheck[(CTX_QUEUE_LENGTH >= 1
                                && CTX_QUEUE_LENGTH < 0xFF) ? 1 : -1];
#endif

typedef struct {
   CTX_QIdx     next;
   CTX_EvTime   evTime;
   CTX_EventId  eventId;
   CTX_TaskId   taskId;
} CTX_Event_T;

/* Declared with their real sizes so that bounds checkers (UBSan, static
 * analysers) can see every out-of-range index. */
extern CTX_Task    ctx_taskTable[CTX_TASKID_LIST_END];
extern CTX_Event_T ctx_eventQ[CTX_QUEUE_LENGTH];
extern CTX_QIdx    ctx_waitingQ;
extern CTX_QIdx    ctx_freeQ;

extern void        ctx_processNextEvent(void);
extern void        ctx_wait(CTX_EvTime);

#endif /* CORTX_H */
