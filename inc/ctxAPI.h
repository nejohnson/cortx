/* CoRTX :: Copyright (c) 2024-2025, Neil Johnson */
#ifndef CTXAPI_H
#define CTXAPI_H

#include <stdint.h>
#include <stdbool.h>

typedef uint16_t          CTX_EvTime;
#define CTX_EV_IMMEDIATE  ( 0 )

typedef uint8_t           CTX_TaskId;
typedef uint8_t           CTX_EventId;
#define CTX_EV_INIT       ( 0 )

typedef void(*CTX_Task)(CTX_EventId);

extern void ctxInit(void);
extern void ctxRun(void);
extern bool ctxPostEvent(CTX_TaskId,
                         CTX_EventId,
                         CTX_EvTime);
extern bool ctxCancelEvent(CTX_TaskId,
                           CTX_EventId);

/* ---- Platform hooks: implemented by the port, called by CoRTX ---- */

#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
#define CTX_NORETURN _Noreturn
#elif defined(__GNUC__)
#define CTX_NORETURN __attribute__((noreturn))
#else
#define CTX_NORETURN
#endif

/* Wait for about t time units; return the time actually elapsed. */
extern CTX_EvTime ctxSysDelay(CTX_EvTime t);

/* Called when the event queue is empty.  Must not return. */
extern CTX_NORETURN void ctxSysAbort(void);

/* ---- Tasks: registered by the application ----
 *
 * The application supplies a file called ctxUserTaskList.inc, found on the
 * include path (-I), with one line per task:
 *
 *     CTX_USERTASK( Button_Task )
 *     CTX_USERTASK( UI_Task     )
 *
 * Each task is a function  void Name(CTX_EventId)  and gets an ID called
 * Name_ID.  The order of the list is the order tasks receive CTX_EV_INIT. */

#define CTX_USERTASK(t)	extern void t(CTX_EventId);
#include "ctxUserTaskList.inc"
#undef CTX_USERTASK

#define CTX_USERTASK(t)	t ## _ID ,
enum {
#include "ctxUserTaskList.inc"
   CTX_TASKID_LIST_END
};
#undef CTX_USERTASK

#endif /* CTXAPI_H */
