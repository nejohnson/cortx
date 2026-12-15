/* Unit tests for ctx_processNextEvent */
#include "unity.h"
#include "cortx.h"
#include "mock_platform.h"

extern void mock_tasks_reset(void);
extern int mock_button_task_call_count(void);
extern CTX_EventId mock_button_task_event(int index);

void test_ctxProcEv_dispatches_to_correct_task(void) {
    ctxInit();
    mock_tasks_reset();  /* Clear init calls */
    ctxPostEvent(Button_Task_ID, 5, CTX_EV_IMMEDIATE);
    ctx_processNextEvent();
    TEST_ASSERT_EQUAL(1, mock_button_task_call_count());
}

void test_ctxProcEv_passes_correct_event_id(void) {
    ctxInit();
    mock_tasks_reset();
    ctxPostEvent(Button_Task_ID, 42, CTX_EV_IMMEDIATE);
    ctx_processNextEvent();
    TEST_ASSERT_EQUAL(42, mock_button_task_event(0));
}

void test_ctxProcEv_removes_event_from_queue(void) {
    ctxInit();
    ctxPostEvent(Button_Task_ID, 1, CTX_EV_IMMEDIATE);
    ctx_processNextEvent();
    TEST_ASSERT_EQUAL(CTX_QUEUE_END, ctx_waitingQ);
}

void test_ctxProcEv_empty_queue_calls_abort(void) {
    ctxInit();
    MOCK_EXPECT_ABORT( ctx_processNextEvent() );
    TEST_ASSERT_EQUAL(1, mock_get_abort_call_count());
}

void test_ctxProcEv_waits_for_event_time(void) {
    ctxInit();
    ctxPostEvent(Button_Task_ID, 1, 5);
    mock_set_delay_return(5);
    ctx_processNextEvent();
    TEST_ASSERT_EQUAL(1, mock_get_delay_call_count());
    TEST_ASSERT_EQUAL(5, mock_get_last_delay_arg());
}
