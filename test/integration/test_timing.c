/* Integration tests for timing and delta encoding */
#include "unity.h"
#include "cortx.h"
#include "mock_platform.h"

extern void mock_tasks_reset(void);
extern int mock_button_task_call_count(void);
extern int mock_ui_task_call_count(void);
extern int mock_display_task_call_count(void);
extern CTX_EventId mock_button_task_event(int index);
extern CTX_EventId mock_ui_task_event(int index);

void test_timing_out_of_order_insertion(void) {
    ctxInit();
    mock_tasks_reset();
    /* Post out of order: t=10, t=5, t=15 */
    ctxPostEvent(Button_Task_ID, 1, 10);
    ctxPostEvent(UI_Task_ID, 2, 5);
    ctxPostEvent(Display_Task_ID, 3, 15);
    /* Queue should be: UI(5) -> Button(10) -> Display(15) */
    CTX_QIdx first = ctx_waitingQ;
    CTX_QIdx second = ctx_eventQ[first].next;
    CTX_QIdx third = ctx_eventQ[second].next;
    TEST_ASSERT_EQUAL(UI_Task_ID, ctx_eventQ[first].taskId);
    TEST_ASSERT_EQUAL(Button_Task_ID, ctx_eventQ[second].taskId);
    TEST_ASSERT_EQUAL(Display_Task_ID, ctx_eventQ[third].taskId);
}

void test_timing_immediate_jumps_queue(void) {
    ctxInit();
    mock_tasks_reset();
    ctxPostEvent(Button_Task_ID, 1, 10);
    ctxPostEvent(UI_Task_ID, 2, 5);
    ctxPostEvent(Display_Task_ID, 3, CTX_EV_IMMEDIATE);
    /* Immediate should be first */
    TEST_ASSERT_EQUAL(Display_Task_ID, ctx_eventQ[ctx_waitingQ].taskId);
    TEST_ASSERT_EQUAL(0, ctx_eventQ[ctx_waitingQ].evTime);
}

void test_timing_delta_chain_integrity(void) {
    ctxInit();
    mock_tasks_reset();
    ctxPostEvent(Button_Task_ID, 1, 10);
    ctxPostEvent(UI_Task_ID, 2, 25);
    ctxPostEvent(Display_Task_ID, 3, 40);
    /* Deltas: 10, 15 (25-10), 15 (40-25) */
    CTX_QIdx first = ctx_waitingQ;
    CTX_QIdx second = ctx_eventQ[first].next;
    CTX_QIdx third = ctx_eventQ[second].next;
    TEST_ASSERT_EQUAL(10, ctx_eventQ[first].evTime);
    TEST_ASSERT_EQUAL(15, ctx_eventQ[second].evTime);
    TEST_ASSERT_EQUAL(15, ctx_eventQ[third].evTime);
    /* Sum should equal last absolute time */
    CTX_EvTime sum = ctx_eventQ[first].evTime +
                     ctx_eventQ[second].evTime +
                     ctx_eventQ[third].evTime;
    TEST_ASSERT_EQUAL(40, sum);
}

void test_timing_cancel_preserves_deltas(void) {
    ctxInit();
    mock_tasks_reset();
    ctxPostEvent(Button_Task_ID, 1, 10);
    ctxPostEvent(UI_Task_ID, 2, 20);
    ctxPostEvent(Display_Task_ID, 3, 30);
    /* Cancel middle (UI) */
    ctxCancelEvent(UI_Task_ID, 2);
    /* Button(10) -> Display(30): Display absorbs UI's delta */
    CTX_QIdx first = ctx_waitingQ;
    CTX_QIdx second = ctx_eventQ[first].next;
    TEST_ASSERT_EQUAL(10, ctx_eventQ[first].evTime);
    TEST_ASSERT_EQUAL(20, ctx_eventQ[second].evTime);
}

void test_timing_same_time_fifo(void) {
    ctxInit();
    mock_tasks_reset();
    ctxPostEvent(Button_Task_ID, 1, 10);
    ctxPostEvent(UI_Task_ID, 2, 10);
    ctxPostEvent(Display_Task_ID, 3, 10);
    /* All at same time - should maintain insertion order */
    CTX_QIdx first = ctx_waitingQ;
    CTX_QIdx second = ctx_eventQ[first].next;
    CTX_QIdx third = ctx_eventQ[second].next;
    TEST_ASSERT_EQUAL(Button_Task_ID, ctx_eventQ[first].taskId);
    TEST_ASSERT_EQUAL(UI_Task_ID, ctx_eventQ[second].taskId);
    TEST_ASSERT_EQUAL(Display_Task_ID, ctx_eventQ[third].taskId);
}

void test_timing_zero_delay_vs_immediate(void) {
    ctxInit();
    mock_tasks_reset();
    /* Both zero and CTX_EV_IMMEDIATE are 0 */
    ctxPostEvent(Button_Task_ID, 1, 0);
    ctxPostEvent(UI_Task_ID, 2, CTX_EV_IMMEDIATE);
    /* Both should have evTime = 0 */
    CTX_QIdx first = ctx_waitingQ;
    CTX_QIdx second = ctx_eventQ[first].next;
    TEST_ASSERT_EQUAL(0, ctx_eventQ[first].evTime);
    TEST_ASSERT_EQUAL(0, ctx_eventQ[second].evTime);
}

/* Regression: after a mid-queue cancel, remaining events still fire at
 * their original absolute times (Button t=10, Display t=30). */
void test_timing_cancel_middle_keeps_absolute_times(void) {
    ctxInit();
    mock_tasks_reset();
    mock_set_delay_return(1000);          /* one ctxSysDelay call per wait */
    ctxPostEvent(Button_Task_ID, 1, 10);
    ctxPostEvent(UI_Task_ID, 2, 20);
    ctxPostEvent(Display_Task_ID, 3, 30);
    ctxCancelEvent(UI_Task_ID, 2);
    ctx_processNextEvent();
    TEST_ASSERT_EQUAL(10, mock_get_last_delay_arg());   /* Button at t=10 */
    ctx_processNextEvent();
    TEST_ASSERT_EQUAL(20, mock_get_last_delay_arg());   /* Display 20 later => t=30 */
}

/* Regression: dispatching an event must not delay its successor.
 * Button t=10, UI t=20 => UI should wait 10 more ticks after Button. */
void test_timing_dispatch_does_not_delay_successor(void) {
    ctxInit();
    mock_tasks_reset();
    mock_set_delay_return(1000);
    ctxPostEvent(Button_Task_ID, 1, 10);
    ctxPostEvent(UI_Task_ID, 2, 20);
    ctx_processNextEvent();
    TEST_ASSERT_EQUAL(10, mock_get_last_delay_arg());
    ctx_processNextEvent();
    TEST_ASSERT_EQUAL(10, mock_get_last_delay_arg());
}
