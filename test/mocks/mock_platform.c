/* Mock platform functions for testing */
#include <stdlib.h>
#include "unity.h"
#include "mock_platform.h"

jmp_buf mock_abort_jmp;
int mock_abort_armed = 0;

static CTX_EvTime delay_return_value = 1;
static int delay_call_count = 0;
static CTX_EvTime last_delay_arg = 0;

static int abort_call_count = 0;

void mock_platform_reset(void) {
    delay_return_value = 1;
    delay_call_count = 0;
    last_delay_arg = 0;
    abort_call_count = 0;
    mock_abort_armed = 0;
}

void mock_set_delay_return(CTX_EvTime value) {
    delay_return_value = value;
}

int mock_get_delay_call_count(void) {
    return delay_call_count;
}

CTX_EvTime mock_get_last_delay_arg(void) {
    return last_delay_arg;
}

CTX_EvTime ctxSysDelay(CTX_EvTime t) {
    delay_call_count++;
    last_delay_arg = t;
    return delay_return_value;
}

int mock_get_abort_call_count(void) {
    return abort_call_count;
}

void ctxSysAbort(void) {
    abort_call_count++;
    if (mock_abort_armed)
        longjmp(mock_abort_jmp, 1);
    TEST_FAIL_MESSAGE("unexpected ctxSysAbort()");
    abort();   /* not reached: TEST_FAIL does not return */
}
