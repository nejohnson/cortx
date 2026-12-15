/* How the choice of ctxSysDelay() implementation ("port model") determines
 * timing accuracy.  These tests back the claims in the Timing and Porting
 * guides:
 *
 *   - the scheduler measures each event from the *scheduled* time of the
 *     previous one, so a port driven by an absolute clock does not drift
 *     however long handlers take;
 *   - a port that merely waits t ticks from the moment it is called drifts
 *     by the handler run time on every event;
 *   - late events (after an overrunning handler) run back to back and the
 *     schedule then recovers, with nothing skipped;
 *   - ctxSysDelay() must return t once the wait is complete, not the wall
 *     time it spent.
 *
 * The task is periodic: every PERIOD ticks it records the time, "runs" for
 * WORK ticks (or OVERRUN ticks for one chosen event) and posts itself again. */
#include "unity.h"
#include "cortx.h"
#include "mock_platform.h"

extern void mock_tasks_reset(void);
extern void mock_button_task_set_hook(void (*hook)(CTX_EventId));

#define PERIOD   10
#define WORK      3
#define EVENTS  100

static uint32_t fired[EVENTS];      /* clock value at each dispatch */
static int      nfired;
static int      overrunAt;          /* 1-based event that runs long, or 0 */
static uint32_t overrunTicks;

static void periodic(CTX_EventId id)
{
    if (id == CTX_EV_INIT)
        return;
    fired[nfired++] = mock_clock_now();
    mock_clock_advance((nfired == overrunAt) ? overrunTicks : WORK);
    if (nfired < EVENTS)
        ctxPostEvent(Button_Task_ID, 1, PERIOD);
}

static void run_periodic(MockPortModel model, int overrunEvent, uint32_t overrun)
{
    mock_set_port_model(model);
    ctxInit();
    mock_tasks_reset();
    mock_button_task_set_hook(periodic);

    nfired = 0;
    overrunAt = overrunEvent;
    overrunTicks = overrun;

    ctxPostEvent(Button_Task_ID, 1, PERIOD);
    for (int i = 0; i < EVENTS; i++)
        ctx_processNextEvent();
    TEST_ASSERT_EQUAL_INT(EVENTS, nfired);
}

/* Event k (1-based) is due at k * PERIOD. */
static uint32_t due(int k) { return (uint32_t)k * PERIOD; }

void test_port_pure_delay_drifts_by_handler_time(void)
{
    run_periodic(MOCK_PORT_PURE_DELAY, 0, 0);

    TEST_ASSERT_EQUAL_UINT32(due(1), fired[0]);
    /* Event k fires at k*PERIOD + (k-1)*WORK: WORK ticks of drift per event. */
    TEST_ASSERT_EQUAL_UINT32(due(50)  + 49 * WORK, fired[49]);
    TEST_ASSERT_EQUAL_UINT32(due(100) + 99 * WORK, fired[99]);      /* 1297 */
}

void test_port_clock_driven_does_not_drift(void)
{
    run_periodic(MOCK_PORT_CLOCK_DRIVEN, 0, 0);

    for (int k = 1; k <= EVENTS; k++)
        TEST_ASSERT_EQUAL_UINT32_MESSAGE(due(k), fired[k - 1], "event not on schedule");
    TEST_ASSERT_EQUAL_UINT32(1000, fired[99]);
    TEST_ASSERT_EQUAL_INT(EVENTS, mock_get_delay_call_count());     /* one wait each */
}

/* One handler runs 35 ticks (3.5 periods): the events it held up run late,
 * back to back, and the schedule is then exactly back on time. */
void test_port_clock_driven_recovers_from_overrun(void)
{
    run_periodic(MOCK_PORT_CLOCK_DRIVEN, 20, 35);

    TEST_ASSERT_EQUAL_UINT32(200, fired[19]);       /* the long one starts on time */
    TEST_ASSERT_EQUAL_UINT32(235, fired[20]);       /* due 210, ran late */
    TEST_ASSERT_EQUAL_UINT32(238, fired[21]);       /* due 220 */
    TEST_ASSERT_EQUAL_UINT32(241, fired[22]);       /* due 230 */
    TEST_ASSERT_EQUAL_UINT32(244, fired[23]);       /* due 240 */
    TEST_ASSERT_EQUAL_UINT32(250, fired[24]);       /* caught up: on time again */

    for (int k = 1; k <= EVENTS; k++)               /* never early, never lost */
        TEST_ASSERT_TRUE_MESSAGE(fired[k - 1] >= due(k), "event fired early");
    TEST_ASSERT_EQUAL_UINT32(1000, fired[99]);
}

/* Returning the wall time spent in ctxSysDelay() (less than t whenever a
 * handler has used up part of the wait) makes the scheduler ask again for the
 * remainder, which pushes the deadline out a second time. */
void test_port_returning_elapsed_time_breaks_timing(void)
{
    run_periodic(MOCK_PORT_ELAPSED_RETURN, 0, 0);

    TEST_ASSERT_TRUE(mock_get_delay_call_count() > EVENTS);         /* repeated waits */
    TEST_ASSERT_TRUE(fired[99] > due(100));                         /* and drift */
}
