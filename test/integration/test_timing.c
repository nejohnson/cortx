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
    CTX_QIdx first = _ctxWaitingQ;
    CTX_QIdx second = _ctxEventQ[first].next;
    CTX_QIdx third = _ctxEventQ[second].next;
    TEST_ASSERT_EQUAL(UI_Task_ID, _ctxEventQ[first].taskId);
    TEST_ASSERT_EQUAL(Button_Task_ID, _ctxEventQ[second].taskId);
    TEST_ASSERT_EQUAL(Display_Task_ID, _ctxEventQ[third].taskId);
}

void test_timing_immediate_jumps_queue(void) {
    ctxInit();
    mock_tasks_reset();
    ctxPostEvent(Button_Task_ID, 1, 10);
    ctxPostEvent(UI_Task_ID, 2, 5);
    ctxPostEvent(Display_Task_ID, 3, CTX_EV_IMMEDIATE);
    /* Immediate should be first */
    TEST_ASSERT_EQUAL(Display_Task_ID, _ctxEventQ[_ctxWaitingQ].taskId);
    TEST_ASSERT_EQUAL(0, _ctxEventQ[_ctxWaitingQ].evTime);
}

void test_timing_delta_chain_integrity(void) {
    ctxInit();
    mock_tasks_reset();
    ctxPostEvent(Button_Task_ID, 1, 10);
    ctxPostEvent(UI_Task_ID, 2, 25);
    ctxPostEvent(Display_Task_ID, 3, 40);
    /* Deltas: 10, 15 (25-10), 15 (40-25) */
    CTX_QIdx first = _ctxWaitingQ;
    CTX_QIdx second = _ctxEventQ[first].next;
    CTX_QIdx third = _ctxEventQ[second].next;
    TEST_ASSERT_EQUAL(10, _ctxEventQ[first].evTime);
    TEST_ASSERT_EQUAL(15, _ctxEventQ[second].evTime);
    TEST_ASSERT_EQUAL(15, _ctxEventQ[third].evTime);
    /* Sum should equal last absolute time */
    CTX_EvTime sum = _ctxEventQ[first].evTime +
                     _ctxEventQ[second].evTime +
                     _ctxEventQ[third].evTime;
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
    CTX_QIdx first = _ctxWaitingQ;
    CTX_QIdx second = _ctxEventQ[first].next;
    TEST_ASSERT_EQUAL(10, _ctxEventQ[first].evTime);
    TEST_ASSERT_EQUAL(20, _ctxEventQ[second].evTime);
}

void test_timing_same_time_fifo(void) {
    ctxInit();
    mock_tasks_reset();
    ctxPostEvent(Button_Task_ID, 1, 10);
    ctxPostEvent(UI_Task_ID, 2, 10);
    ctxPostEvent(Display_Task_ID, 3, 10);
    /* All at same time - should maintain insertion order */
    CTX_QIdx first = _ctxWaitingQ;
    CTX_QIdx second = _ctxEventQ[first].next;
    CTX_QIdx third = _ctxEventQ[second].next;
    TEST_ASSERT_EQUAL(Button_Task_ID, _ctxEventQ[first].taskId);
    TEST_ASSERT_EQUAL(UI_Task_ID, _ctxEventQ[second].taskId);
    TEST_ASSERT_EQUAL(Display_Task_ID, _ctxEventQ[third].taskId);
}

void test_timing_zero_delay_vs_immediate(void) {
    ctxInit();
    mock_tasks_reset();
    /* Both zero and CTX_EV_IMMEDIATE are 0 */
    ctxPostEvent(Button_Task_ID, 1, 0);
    ctxPostEvent(UI_Task_ID, 2, CTX_EV_IMMEDIATE);
    /* Both should have evTime = 0 */
    CTX_QIdx first = _ctxWaitingQ;
    CTX_QIdx second = _ctxEventQ[first].next;
    TEST_ASSERT_EQUAL(0, _ctxEventQ[first].evTime);
    TEST_ASSERT_EQUAL(0, _ctxEventQ[second].evTime);
}
