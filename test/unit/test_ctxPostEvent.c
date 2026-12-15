/* Unit tests for ctxPostEvent */
#include "unity.h"
#include "cortx.h"
#include "mock_platform.h"

extern void mock_tasks_reset(void);

void test_ctxPostEvent_to_empty_queue(void) {
    ctxInit();
    bool result = ctxPostEvent(Button_Task_ID, 1, 10);
    TEST_ASSERT_TRUE(result);
    TEST_ASSERT_NOT_EQUAL(CTX_QUEUE_END, ctx_waitingQ);
    TEST_ASSERT_EQUAL(Button_Task_ID, ctx_eventQ[ctx_waitingQ].taskId);
    TEST_ASSERT_EQUAL(1, ctx_eventQ[ctx_waitingQ].eventId);
    TEST_ASSERT_EQUAL(10, ctx_eventQ[ctx_waitingQ].evTime);
}

void test_ctxPostEvent_immediate_goes_to_front(void) {
    ctxInit();
    ctxPostEvent(Button_Task_ID, 1, 10);
    ctxPostEvent(UI_Task_ID, 2, CTX_EV_IMMEDIATE);
    TEST_ASSERT_EQUAL(UI_Task_ID, ctx_eventQ[ctx_waitingQ].taskId);
    TEST_ASSERT_EQUAL(0, ctx_eventQ[ctx_waitingQ].evTime);
}

void test_ctxPostEvent_ordered_by_time(void) {
    ctxInit();
    ctxPostEvent(Button_Task_ID, 1, 10);
    ctxPostEvent(UI_Task_ID, 2, 5);
    /* UI_Task (t=5) should be first */
    TEST_ASSERT_EQUAL(UI_Task_ID, ctx_eventQ[ctx_waitingQ].taskId);
}

void test_ctxPostEvent_delta_encoding(void) {
    ctxInit();
    ctxPostEvent(Button_Task_ID, 1, 10);
    ctxPostEvent(UI_Task_ID, 2, 15);
    /* First event: t=10, second event: delta=5 (15-10) */
    CTX_QIdx first = ctx_waitingQ;
    CTX_QIdx second = ctx_eventQ[first].next;
    TEST_ASSERT_EQUAL(10, ctx_eventQ[first].evTime);
    TEST_ASSERT_EQUAL(5, ctx_eventQ[second].evTime);
}

void test_ctxPostEvent_adjusts_successor_delta(void) {
    ctxInit();
    ctxPostEvent(Button_Task_ID, 1, 10);
    ctxPostEvent(UI_Task_ID, 2, 20);
    /* Insert at t=15, between 10 and 20 */
    ctxPostEvent(Display_Task_ID, 3, 15);
    CTX_QIdx first = ctx_waitingQ;
    CTX_QIdx second = ctx_eventQ[first].next;
    CTX_QIdx third = ctx_eventQ[second].next;
    TEST_ASSERT_EQUAL(10, ctx_eventQ[first].evTime);   /* Button at t=10 */
    TEST_ASSERT_EQUAL(5, ctx_eventQ[second].evTime);   /* Display delta=5 (15-10) */
    TEST_ASSERT_EQUAL(5, ctx_eventQ[third].evTime);    /* UI delta=5 (20-15) */
}

void test_ctxPostEvent_full_queue_returns_false(void) {
    ctxInit();
    /* Fill the queue */
    for (int i = 0; i < CTX_QUEUE_LENGTH; i++) {
        TEST_ASSERT_TRUE(ctxPostEvent(Button_Task_ID, i, i + 1));
    }
    /* Next post should fail */
    TEST_ASSERT_FALSE(ctxPostEvent(Button_Task_ID, 99, 100));
}

void test_ctxPostEvent_consumes_free_slot(void) {
    ctxInit();
    CTX_QIdx initial_free = ctx_freeQ;
    ctxPostEvent(Button_Task_ID, 1, 10);
    TEST_ASSERT_NOT_EQUAL(initial_free, ctx_freeQ);
}

/* A task ID with no task behind it is a programming error: abort, and leave
 * the queue untouched. */
void test_ctxPostEvent_invalid_task_aborts(void) {
    ctxInit();
    ctxPostEvent(Button_Task_ID, 1, 10);
    CTX_QIdx waiting = ctx_waitingQ, free_ = ctx_freeQ;

    MOCK_EXPECT_ABORT( ctxPostEvent(CTX_TASKID_LIST_END, 1, 10) );
    TEST_ASSERT_EQUAL(1, mock_get_abort_call_count());
    TEST_ASSERT_EQUAL(waiting, ctx_waitingQ);
    TEST_ASSERT_EQUAL(free_, ctx_freeQ);

    MOCK_EXPECT_ABORT( ctxPostEvent(255, 1, 10) );
    TEST_ASSERT_EQUAL(2, mock_get_abort_call_count());
}

/* ...but every real task ID, including the last, is accepted. */
void test_ctxPostEvent_last_valid_task_accepted(void) {
    ctxInit();
    TEST_ASSERT_TRUE(ctxPostEvent(CTX_TASKID_LIST_END - 1, 1, 10));
    TEST_ASSERT_EQUAL(0, mock_get_abort_call_count());
}
