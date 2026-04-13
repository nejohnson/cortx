/* Unit tests for ctxPostEvent */
#include "unity.h"
#include "cortx.h"
#include "mock_platform.h"

extern void mock_tasks_reset(void);

void test_ctxPostEvent_to_empty_queue(void) {
    ctxInit();
    bool result = ctxPostEvent(Button_Task_ID, 1, 10);
    TEST_ASSERT_TRUE(result);
    TEST_ASSERT_NOT_EQUAL(CTX_QUEUE_END, _ctxWaitingQ);
    TEST_ASSERT_EQUAL(Button_Task_ID, _ctxEventQ[_ctxWaitingQ].taskId);
    TEST_ASSERT_EQUAL(1, _ctxEventQ[_ctxWaitingQ].eventId);
    TEST_ASSERT_EQUAL(10, _ctxEventQ[_ctxWaitingQ].evTime);
}

void test_ctxPostEvent_immediate_goes_to_front(void) {
    ctxInit();
    ctxPostEvent(Button_Task_ID, 1, 10);
    ctxPostEvent(UI_Task_ID, 2, CTX_EV_IMMEDIATE);
    TEST_ASSERT_EQUAL(UI_Task_ID, _ctxEventQ[_ctxWaitingQ].taskId);
    TEST_ASSERT_EQUAL(0, _ctxEventQ[_ctxWaitingQ].evTime);
}

void test_ctxPostEvent_ordered_by_time(void) {
    ctxInit();
    ctxPostEvent(Button_Task_ID, 1, 10);
    ctxPostEvent(UI_Task_ID, 2, 5);
    /* UI_Task (t=5) should be first */
    TEST_ASSERT_EQUAL(UI_Task_ID, _ctxEventQ[_ctxWaitingQ].taskId);
}

void test_ctxPostEvent_delta_encoding(void) {
    ctxInit();
    ctxPostEvent(Button_Task_ID, 1, 10);
    ctxPostEvent(UI_Task_ID, 2, 15);
    /* First event: t=10, second event: delta=5 (15-10) */
    CTX_QIdx first = _ctxWaitingQ;
    CTX_QIdx second = _ctxEventQ[first].next;
    TEST_ASSERT_EQUAL(10, _ctxEventQ[first].evTime);
    TEST_ASSERT_EQUAL(5, _ctxEventQ[second].evTime);
}

void test_ctxPostEvent_adjusts_successor_delta(void) {
    ctxInit();
    ctxPostEvent(Button_Task_ID, 1, 10);
    ctxPostEvent(UI_Task_ID, 2, 20);
    /* Insert at t=15, between 10 and 20 */
    ctxPostEvent(Display_Task_ID, 3, 15);
    CTX_QIdx first = _ctxWaitingQ;
    CTX_QIdx second = _ctxEventQ[first].next;
    CTX_QIdx third = _ctxEventQ[second].next;
    TEST_ASSERT_EQUAL(10, _ctxEventQ[first].evTime);   /* Button at t=10 */
    TEST_ASSERT_EQUAL(5, _ctxEventQ[second].evTime);   /* Display delta=5 (15-10) */
    TEST_ASSERT_EQUAL(5, _ctxEventQ[third].evTime);    /* UI delta=5 (20-15) */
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
    CTX_QIdx initial_free = _ctxFreeQ;
    ctxPostEvent(Button_Task_ID, 1, 10);
    TEST_ASSERT_NOT_EQUAL(initial_free, _ctxFreeQ);
}
