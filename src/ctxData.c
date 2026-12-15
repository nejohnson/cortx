/* CoRTX :: Copyright (c) 2024-2025, Neil Johnson */
#include "cortx.h"

#define CTX_USERTASK(t)	t ,
CTX_Task ctx_taskTable[] = {
#include "ctxUserTaskList.inc"
};
#undef CTX_USERTASK

CTX_Event_T ctx_eventQ[CTX_QUEUE_LENGTH];
CTX_QIdx    ctx_waitingQ;
CTX_QIdx    ctx_freeQ;
