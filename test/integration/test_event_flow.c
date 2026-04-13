/* Integration tests for event flow */
#include "unity.h"
#include "cortx.h"
#include "mock_platform.h"

extern void mock_tasks_reset(void);
extern int mock_button_task_call_count(void);
extern int mock_ui_task_call_count(void);
extern CTX_EventId mock_button_task_event(int index);
extern CTX_EventId mock_ui_task_event(int index);
extern void mock_task_set_loop(CTX_TaskId id, int count, CTX_EvTime delay);
extern int mock_task_loop_remaining(void);

void test_event_flow_post_process_receive(void) {
    ctxInit();
    mock_tasks_reset();
    ctxPostEvent(Button_Task_ID, 7, CTX_EV_IMMEDIATE);
    _ctxProcessNextEvent();
    TEST_ASSERT_EQUAL(1, mock_button_task_call_count());
    TEST_ASSERT_EQUAL(7, mock_button_task_event(0));
}

void test_event_flow_self_posting_task(void) {
    ctxInit();
    mock_tasks_reset();
    mock_task_set_loop(Button_Task_ID, 3, CTX_EV_IMMEDIATE);
    ctxPostEvent(Button_Task_ID, 1, CTX_EV_IMMEDIATE);
    /* Process 4 times: initial + 3 self-posts */
    _ctxProcessNextEvent();
    _ctxProcessNextEvent();
    _ctxProcessNextEvent();
    _ctxProcessNextEvent();
    TEST_ASSERT_EQUAL(4, mock_button_task_call_count());
    TEST_ASSERT_EQUAL(0, mock_task_loop_remaining());
}

void test_event_flow_cross_task_posting(void) {
    ctxInit();
    mock_tasks_reset();
    /* Post to Button, which will post to UI via loop mechanism */
    /* For this test, manually post both */
    ctxPostEvent(Button_Task_ID, 1, CTX_EV_IMMEDIATE);
    ctxPostEvent(UI_Task_ID, 2, CTX_EV_IMMEDIATE);
    _ctxProcessNextEvent();
    _ctxProcessNextEvent();
    TEST_ASSERT_EQUAL(1, mock_button_task_call_count());
    TEST_ASSERT_EQUAL(1, mock_ui_task_call_count());
}

void test_event_flow_post_during_handler(void) {
    ctxInit();
    mock_tasks_reset();
    mock_task_set_loop(Button_Task_ID, 1, 5);
    ctxPostEvent(Button_Task_ID, 1, CTX_EV_IMMEDIATE);
    _ctxProcessNextEvent();
    /* Button handler posted a new event */
    TEST_ASSERT_NOT_EQUAL(CTX_QUEUE_END, _ctxWaitingQ);
    TEST_ASSERT_EQUAL(Button_Task_ID, _ctxEventQ[_ctxWaitingQ].taskId);
}

void test_event_flow_multiple_tasks_interleaved(void) {
    ctxInit();
    mock_tasks_reset();
    ctxPostEvent(Button_Task_ID, 1, 10);
    ctxPostEvent(UI_Task_ID, 2, 5);
    ctxPostEvent(Button_Task_ID, 3, 15);
    /* Process order: UI(5), Button(10), Button(15) */
    mock_set_delay_return(100);  /* Fast-forward time */
    _ctxProcessNextEvent();
    TEST_ASSERT_EQUAL(1, mock_ui_task_call_count());
    _ctxProcessNextEvent();
    TEST_ASSERT_EQUAL(1, mock_button_task_call_count());
    _ctxProcessNextEvent();
    TEST_ASSERT_EQUAL(2, mock_button_task_call_count());
}
