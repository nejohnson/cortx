/* Unit tests for ctxCancelEvent */
#include "unity.h"
#include "cortx.h"
#include "mock_platform.h"

extern void mock_tasks_reset(void);

void test_ctxCancelEvent_head(void) {
    ctxInit();
    ctxPostEvent(Button_Task_ID, 1, 10);
    ctxPostEvent(UI_Task_ID, 2, 20);
    bool result = ctxCancelEvent(Button_Task_ID, 1);
    TEST_ASSERT_TRUE(result);
    TEST_ASSERT_EQUAL(UI_Task_ID, _ctxEventQ[_ctxWaitingQ].taskId);
}

void test_ctxCancelEvent_middle(void) {
    ctxInit();
    ctxPostEvent(Button_Task_ID, 1, 10);
    ctxPostEvent(UI_Task_ID, 2, 20);
    ctxPostEvent(Display_Task_ID, 3, 30);
    bool result = ctxCancelEvent(UI_Task_ID, 2);
    TEST_ASSERT_TRUE(result);
    /* Verify Button -> Display */
    CTX_QIdx first = _ctxWaitingQ;
    CTX_QIdx second = _ctxEventQ[first].next;
    TEST_ASSERT_EQUAL(Button_Task_ID, _ctxEventQ[first].taskId);
    TEST_ASSERT_EQUAL(Display_Task_ID, _ctxEventQ[second].taskId);
}

void test_ctxCancelEvent_tail(void) {
    ctxInit();
    ctxPostEvent(Button_Task_ID, 1, 10);
    ctxPostEvent(UI_Task_ID, 2, 20);
    bool result = ctxCancelEvent(UI_Task_ID, 2);
    TEST_ASSERT_TRUE(result);
    TEST_ASSERT_EQUAL(CTX_QUEUE_END, _ctxEventQ[_ctxWaitingQ].next);
}

void test_ctxCancelEvent_nonexistent_returns_false(void) {
    ctxInit();
    ctxPostEvent(Button_Task_ID, 1, 10);
    bool result = ctxCancelEvent(Button_Task_ID, 99);
    TEST_ASSERT_FALSE(result);
}

void test_ctxCancelEvent_empty_queue_returns_false(void) {
    ctxInit();
    bool result = ctxCancelEvent(Button_Task_ID, 1);
    TEST_ASSERT_FALSE(result);
}

void test_ctxCancelEvent_returns_to_free_list(void) {
    ctxInit();
    ctxPostEvent(Button_Task_ID, 1, 10);
    CTX_QIdx used_slot = _ctxWaitingQ;
    ctxCancelEvent(Button_Task_ID, 1);
    TEST_ASSERT_EQUAL(used_slot, _ctxFreeQ);
}

void test_ctxCancelEvent_deep_in_queue(void) {
    ctxInit();
    ctxPostEvent(Button_Task_ID, 1, 10);
    ctxPostEvent(UI_Task_ID, 2, 20);
    ctxPostEvent(Display_Task_ID, 3, 30);
    ctxPostEvent(Serial_Task_ID, 4, 40);
    /* Cancel 4th element - loop must iterate twice */
    bool result = ctxCancelEvent(Serial_Task_ID, 4);
    TEST_ASSERT_TRUE(result);
    /* Verify chain: Button -> UI -> Display */
    CTX_QIdx first = _ctxWaitingQ;
    CTX_QIdx second = _ctxEventQ[first].next;
    CTX_QIdx third = _ctxEventQ[second].next;
    TEST_ASSERT_EQUAL(Button_Task_ID, _ctxEventQ[first].taskId);
    TEST_ASSERT_EQUAL(UI_Task_ID, _ctxEventQ[second].taskId);
    TEST_ASSERT_EQUAL(Display_Task_ID, _ctxEventQ[third].taskId);
    TEST_ASSERT_EQUAL(CTX_QUEUE_END, _ctxEventQ[third].next);
}

void test_ctxCancelEvent_adjusts_successor_delta(void) {
    ctxInit();
    ctxPostEvent(Button_Task_ID, 1, 10);
    ctxPostEvent(UI_Task_ID, 2, 20);
    ctxPostEvent(Display_Task_ID, 3, 30);
    /* Cancel middle (UI at t=20, delta=10) */
    ctxCancelEvent(UI_Task_ID, 2);
    /* Button absorbs UI's delta: 10 + 10 = 20, Display keeps delta=10 */
    CTX_QIdx first = _ctxWaitingQ;
    CTX_QIdx second = _ctxEventQ[first].next;
    TEST_ASSERT_EQUAL(20, _ctxEventQ[first].evTime);  /* Button absorbed UI's delta */
    TEST_ASSERT_EQUAL(10, _ctxEventQ[second].evTime); /* Display unchanged */
}
