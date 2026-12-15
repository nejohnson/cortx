/* Unit tests for ctx_wait */
#include "unity.h"
#include "cortx.h"
#include "mock_platform.h"

extern void mock_tasks_reset(void);

void test_ctxWait_zero_returns_immediately(void) {
    mock_platform_reset();
    ctx_wait(0);
    TEST_ASSERT_EQUAL(0, mock_get_delay_call_count());
}

void test_ctxWait_single_delay(void) {
    mock_platform_reset();
    mock_set_delay_return(10);
    ctx_wait(10);
    TEST_ASSERT_EQUAL(1, mock_get_delay_call_count());
}

void test_ctxWait_loops_until_complete(void) {
    mock_platform_reset();
    mock_set_delay_return(3);
    ctx_wait(10);
    /* 10/3 = 4 calls needed (3+3+3+1) */
    TEST_ASSERT_EQUAL(4, mock_get_delay_call_count());
}

void test_ctxWait_handles_overshoot(void) {
    mock_platform_reset();
    mock_set_delay_return(15);  /* Returns more than requested */
    ctx_wait(10);
    TEST_ASSERT_EQUAL(1, mock_get_delay_call_count());
}
