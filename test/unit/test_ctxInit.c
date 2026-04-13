/* Unit tests for ctxInit */
#include "unity.h"
#include "cortx.h"
#include "mock_platform.h"

extern void mock_tasks_reset(void);
extern int mock_button_task_call_count(void);
extern int mock_ui_task_call_count(void);
extern int mock_display_task_call_count(void);
extern int mock_serial_task_call_count(void);
extern CTX_EventId mock_button_task_event(int index);

void test_ctxInit_sets_waiting_queue_empty(void) {
    ctxInit();
    TEST_ASSERT_EQUAL(CTX_QUEUE_END, _ctxWaitingQ);
}

void test_ctxInit_sets_free_queue_to_zero(void) {
    ctxInit();
    TEST_ASSERT_EQUAL(0, _ctxFreeQ);
}

void test_ctxInit_links_free_list(void) {
    ctxInit();
    for (CTX_QIdx i = 0; i < CTX_QUEUE_LENGTH - 1; i++) {
        TEST_ASSERT_EQUAL(i + 1, _ctxEventQ[i].next);
    }
    TEST_ASSERT_EQUAL(CTX_QUEUE_END, _ctxEventQ[CTX_QUEUE_LENGTH - 1].next);
}

void test_ctxInit_calls_all_tasks_with_init(void) {
    ctxInit();
    TEST_ASSERT_EQUAL(1, mock_button_task_call_count());
    TEST_ASSERT_EQUAL(1, mock_ui_task_call_count());
    TEST_ASSERT_EQUAL(1, mock_display_task_call_count());
    TEST_ASSERT_EQUAL(1, mock_serial_task_call_count());
    TEST_ASSERT_EQUAL(CTX_EV_INIT, mock_button_task_event(0));
}
