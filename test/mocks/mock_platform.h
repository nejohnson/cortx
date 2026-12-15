/* Mock platform functions for testing */
#ifndef MOCK_PLATFORM_H
#define MOCK_PLATFORM_H

#include <setjmp.h>
#include "ctxAPI.h"

/* Reset all mock state - call in setUp() */
void mock_platform_reset(void);

/* ctxSysDelay mock control */
void mock_set_delay_return(CTX_EvTime value);
int mock_get_delay_call_count(void);
CTX_EvTime mock_get_last_delay_arg(void);

/* Simulated clock and port models.
 *
 * By default ctxSysDelay is "scripted": it returns whatever
 * mock_set_delay_return() says and no time passes.  A test studying timing
 * can instead select a model of a real port, which keeps a simulated clock
 * (in ticks).  Handlers simulate run time with mock_clock_advance().
 *
 *   PURE_DELAY    waits t ticks from the moment of the call (e.g. sleep(t)).
 *                 Handler time adds to every delay, so timing drifts.
 *   CLOCK_DRIVEN  keeps an absolute deadline, advances it by t per call, and
 *                 waits until the clock reaches it; returns t.  Handler time
 *                 only shortens the next wait, so timing does not drift.
 *   ELAPSED_RETURN  as CLOCK_DRIVEN but returns the wall time spent in the
 *                 call.  This violates the ctxSysDelay contract (return t
 *                 when the wait is complete) and is here to show why. */
typedef enum {
    MOCK_PORT_SCRIPTED = 0,
    MOCK_PORT_PURE_DELAY,
    MOCK_PORT_CLOCK_DRIVEN,
    MOCK_PORT_ELAPSED_RETURN
} MockPortModel;

void mock_set_port_model(MockPortModel model);   /* also zeroes clock and deadline */
uint32_t mock_clock_now(void);
void mock_clock_advance(uint32_t ticks);

/* ctxSysAbort mock control.
 * ctxSysAbort never returns, so the mock longjmps back to the test.  A test
 * that expects an abort wraps the call:
 *     MOCK_EXPECT_ABORT( code_that_aborts() );
 * An abort when none is expected fails the test. */
int mock_get_abort_call_count(void);
extern jmp_buf mock_abort_jmp;
extern int mock_abort_armed;
#define MOCK_EXPECT_ABORT(stmt)                    \
    do {                                           \
        mock_abort_armed = 1;                      \
        if (setjmp(mock_abort_jmp) == 0) { stmt; } \
        mock_abort_armed = 0;                      \
    } while (0)

#endif /* MOCK_PLATFORM_H */
