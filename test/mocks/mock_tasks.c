/* Mock task implementations for testing */
#include "ctxAPI.h"
#include <string.h>

#define MAX_EVENTS_RECORDED 32

/* Per-task tracking */
static int button_task_call_count = 0;
static CTX_EventId button_task_events[MAX_EVENTS_RECORDED];
static int button_task_event_idx = 0;

static int ui_task_call_count = 0;
static CTX_EventId ui_task_events[MAX_EVENTS_RECORDED];
static int ui_task_event_idx = 0;

static int display_task_call_count = 0;
static int serial_task_call_count = 0;

/* Optional hook: lets a test give Button_Task its own behaviour (e.g. to
 * simulate handler run time).  Called for every event, including INIT. */
static void (*button_hook)(CTX_EventId) = 0;

/* Self-posting control */
static CTX_TaskId loop_task_id = 255;
static int loop_remaining = 0;
static CTX_EvTime loop_delay = 0;
static CTX_EventId loop_event_id = 1;

void mock_tasks_reset(void) {
    button_hook = 0;
    button_task_call_count = 0;
    button_task_event_idx = 0;
    memset(button_task_events, 0, sizeof(button_task_events));

    ui_task_call_count = 0;
    ui_task_event_idx = 0;
    memset(ui_task_events, 0, sizeof(ui_task_events));

    display_task_call_count = 0;
    serial_task_call_count = 0;

    loop_task_id = 255;
    loop_remaining = 0;
    loop_delay = 0;
    loop_event_id = 1;
}

/* Accessors for test assertions */
int mock_button_task_call_count(void) {
    return button_task_call_count;
}

CTX_EventId mock_button_task_event(int index) {
    return button_task_events[index];
}

int mock_ui_task_call_count(void) {
    return ui_task_call_count;
}

CTX_EventId mock_ui_task_event(int index) {
    return ui_task_events[index];
}

int mock_display_task_call_count(void) {
    return display_task_call_count;
}

int mock_serial_task_call_count(void) {
    return serial_task_call_count;
}

void mock_button_task_set_hook(void (*hook)(CTX_EventId)) {
    button_hook = hook;
}

/* Configure a task to self-post N times */
void mock_task_set_loop(CTX_TaskId id, int count, CTX_EvTime delay) {
    loop_task_id = id;
    loop_remaining = count;
    loop_delay = delay;
    loop_event_id = 1;
}

int mock_task_loop_remaining(void) {
    return loop_remaining;
}

/* Task implementations */
void Button_Task(CTX_EventId id) {
    button_task_call_count++;
    if (button_hook) button_hook(id);
    if (button_task_event_idx < MAX_EVENTS_RECORDED) {
        button_task_events[button_task_event_idx++] = id;
    }
    if (loop_task_id == Button_Task_ID && loop_remaining > 0) {
        loop_remaining--;
        ctxPostEvent(Button_Task_ID, loop_event_id, loop_delay);
    }
}

void UI_Task(CTX_EventId id) {
    ui_task_call_count++;
    if (ui_task_event_idx < MAX_EVENTS_RECORDED) {
        ui_task_events[ui_task_event_idx++] = id;
    }
    if (loop_task_id == UI_Task_ID && loop_remaining > 0) {
        loop_remaining--;
        ctxPostEvent(UI_Task_ID, loop_event_id, loop_delay);
    }
}

void Display_Task(CTX_EventId id) {
    (void)id;
    display_task_call_count++;
}

void Serial_Task(CTX_EventId id) {
    (void)id;
    serial_task_call_count++;
}
