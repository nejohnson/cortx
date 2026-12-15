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
