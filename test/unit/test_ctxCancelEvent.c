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
    TEST_ASSERT_EQUAL(UI_Task_ID, ctx_eventQ[ctx_waitingQ].taskId);
}

void test_ctxCancelEvent_middle(void) {
    ctxInit();
    ctxPostEvent(Button_Task_ID, 1, 10);
    ctxPostEvent(UI_Task_ID, 2, 20);
    ctxPostEvent(Display_Task_ID, 3, 30);
    bool result = ctxCancelEvent(UI_Task_ID, 2);
    TEST_ASSERT_TRUE(result);
    /* Verify Button -> Display */
    CTX_QIdx first = ctx_waitingQ;
    CTX_QIdx second = ctx_eventQ[first].next;
    TEST_ASSERT_EQUAL(Button_Task_ID, ctx_eventQ[first].taskId);
    TEST_ASSERT_EQUAL(Display_Task_ID, ctx_eventQ[second].taskId);
}

void test_ctxCancelEvent_tail(void) {
    ctxInit();
    ctxPostEvent(Button_Task_ID, 1, 10);
    ctxPostEvent(UI_Task_ID, 2, 20);
    bool result = ctxCancelEvent(UI_Task_ID, 2);
    TEST_ASSERT_TRUE(result);
    TEST_ASSERT_EQUAL(CTX_QUEUE_END, ctx_eventQ[ctx_waitingQ].next);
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
    CTX_QIdx used_slot = ctx_waitingQ;
    ctxCancelEvent(Button_Task_ID, 1);
    TEST_ASSERT_EQUAL(used_slot, ctx_freeQ);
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
    CTX_QIdx first = ctx_waitingQ;
    CTX_QIdx second = ctx_eventQ[first].next;
    CTX_QIdx third = ctx_eventQ[second].next;
    TEST_ASSERT_EQUAL(Button_Task_ID, ctx_eventQ[first].taskId);
    TEST_ASSERT_EQUAL(UI_Task_ID, ctx_eventQ[second].taskId);
    TEST_ASSERT_EQUAL(Display_Task_ID, ctx_eventQ[third].taskId);
    TEST_ASSERT_EQUAL(CTX_QUEUE_END, ctx_eventQ[third].next);
}

void test_ctxCancelEvent_adjusts_successor_delta(void) {
    ctxInit();
    ctxPostEvent(Button_Task_ID, 1, 10);
    ctxPostEvent(UI_Task_ID, 2, 20);
    ctxPostEvent(Display_Task_ID, 3, 30);
    /* Cancel middle (UI at t=20, delta=10) */
    ctxCancelEvent(UI_Task_ID, 2);
    /* Display (successor) absorbs UI's delta: 10 + 10 = 20, Button unchanged */
    CTX_QIdx first = ctx_waitingQ;
    CTX_QIdx second = ctx_eventQ[first].next;
    TEST_ASSERT_EQUAL(10, ctx_eventQ[first].evTime);  /* Button unchanged */
    TEST_ASSERT_EQUAL(20, ctx_eventQ[second].evTime); /* Display absorbed UI's delta */
}

/* Regression: cancelling the tail must not alter the predecessor's delta */
void test_ctxCancelEvent_tail_leaves_predecessor_delta(void) {
    ctxInit();
    ctxPostEvent(Button_Task_ID, 1, 10);
    ctxPostEvent(UI_Task_ID, 2, 20);
    TEST_ASSERT_TRUE(ctxCancelEvent(UI_Task_ID, 2));
    TEST_ASSERT_EQUAL(10, ctx_eventQ[ctx_waitingQ].evTime);
}

/* Regression: cancelling the head must give its delta to the successor */
void test_ctxCancelEvent_head_successor_absorbs_delta(void) {
    ctxInit();
    ctxPostEvent(Button_Task_ID, 1, 10);
    ctxPostEvent(UI_Task_ID, 2, 25);
    TEST_ASSERT_TRUE(ctxCancelEvent(Button_Task_ID, 1));
    TEST_ASSERT_EQUAL(25, ctx_eventQ[ctx_waitingQ].evTime);
}

/* Regression: cancelling the only event must not touch ctx_eventQ[CTX_QUEUE_END]
 * (one past the array).  Primary detection is the ASan build (make asan);
 * this also checks the queue is left consistent. */
void test_ctxCancelEvent_sole_event_empties_queue(void) {
    ctxInit();
    ctxPostEvent(Button_Task_ID, 1, 10);
    TEST_ASSERT_TRUE(ctxCancelEvent(Button_Task_ID, 1));
    TEST_ASSERT_EQUAL(CTX_QUEUE_END, ctx_waitingQ);
    TEST_ASSERT_FALSE(ctxCancelEvent(Button_Task_ID, 1));
}
