/* Model-based tests for the delta-encoded event queue.
 *
 * A random sequence of post / cancel / dispatch operations is applied to the
 * real queue and to a trivially-correct reference model (a list of absolute
 * times kept in order).  After every operation:
 *   - the queue's structure is checked (every slot is on exactly one of the
 *     waiting or free lists, indices in range, no cycles, nothing leaked);
 *   - the queue's contents, decoded from deltas back to absolute times, are
 *     compared with the model;
 * and on every dispatch the time waited and the event delivered are compared
 * with what the model predicts.
 *
 * The random generator is seeded deterministically, so any failure reports a
 * seed and step number that reproduce it exactly. */
#include <stdio.h>
#include <string.h>
#include "unity.h"
#include "cortx.h"
#include "mock_platform.h"

extern void mock_tasks_reset(void);
extern int mock_button_task_call_count(void);
extern int mock_ui_task_call_count(void);
extern CTX_EventId mock_button_task_event(int index);
extern CTX_EventId mock_ui_task_event(int index);

#define NUM_SEEDS   300
#define NUM_STEPS   400

/* ---- reference model --------------------------------------------------- */

typedef struct {
    uint32_t    abs;        /* absolute due time */
    CTX_TaskId  task;
    CTX_EventId event;
} ModelEv;

static ModelEv  model[CTX_QUEUE_LENGTH];
static int      modelCount;
static uint32_t now;        /* time of the most recent dispatch */

static void model_reset(void) { modelCount = 0; now = 0; }

static void model_remove(int k)
{
    for (; k + 1 < modelCount; k++)
        model[k] = model[k + 1];
    modelCount--;
}

/* Insert after every event that is due at or before the new one (FIFO ties) */
static void model_post(CTX_TaskId task, CTX_EventId ev, CTX_EvTime evTime)
{
    uint32_t a = now + evTime;
    int k = modelCount;
    while (k > 0 && model[k - 1].abs > a) {
        model[k] = model[k - 1];
        k--;
    }
    model[k].abs = a;
    model[k].task = task;
    model[k].event = ev;
    modelCount++;
}

static bool model_cancel(CTX_TaskId task, CTX_EventId ev)
{
    for (int k = 0; k < modelCount; k++) {
        if (model[k].task == task && model[k].event == ev) {
            model_remove(k);
            return true;
        }
    }
    return false;
}

/* ---- random numbers ---------------------------------------------------- */

static uint32_t rngState;
static uint32_t rnd(void)
{
    rngState ^= rngState << 13;
    rngState ^= rngState >> 17;
    rngState ^= rngState << 5;
    return rngState;
}

/* ---- checks ------------------------------------------------------------ */

static char where[96];      /* "seed N step M: op" for failure messages */

/* Every slot belongs to exactly one list; indices valid; no cycles. */
static void check_structure(void)
{
    uint8_t seen[CTX_QUEUE_LENGTH];
    int waiting = 0, freed = 0;
    CTX_QIdx i;

    memset(seen, 0, sizeof seen);

    for (i = ctx_waitingQ; i != CTX_QUEUE_END; i = ctx_eventQ[i].next) {
        TEST_ASSERT_TRUE_MESSAGE(i < CTX_QUEUE_LENGTH, where);
        TEST_ASSERT_FALSE_MESSAGE(seen[i], where);   /* cycle or aliasing */
        seen[i] = 1;
        waiting++;
    }
    for (i = ctx_freeQ; i != CTX_QUEUE_END; i = ctx_eventQ[i].next) {
        TEST_ASSERT_TRUE_MESSAGE(i < CTX_QUEUE_LENGTH, where);
        TEST_ASSERT_FALSE_MESSAGE(seen[i], where);   /* in both lists, or cycle */
        seen[i] = 1;
        freed++;
    }
    TEST_ASSERT_EQUAL_INT_MESSAGE(CTX_QUEUE_LENGTH, waiting + freed, where);
}

/* The waiting list, decoded to absolute times, equals the model. */
static void check_against_model(void)
{
    uint32_t t = 0;
    int n = 0;

    for (CTX_QIdx i = ctx_waitingQ; i != CTX_QUEUE_END; i = ctx_eventQ[i].next) {
        TEST_ASSERT_TRUE_MESSAGE(n < modelCount, where);
        t += ctx_eventQ[i].evTime;
        TEST_ASSERT_EQUAL_UINT32_MESSAGE(model[n].abs - now, t, where);
        TEST_ASSERT_EQUAL_UINT8_MESSAGE(model[n].task,  ctx_eventQ[i].taskId,  where);
        TEST_ASSERT_EQUAL_UINT8_MESSAGE(model[n].event, ctx_eventQ[i].eventId, where);
        n++;
    }
    TEST_ASSERT_EQUAL_INT_MESSAGE(modelCount, n, where);
}

static void check_all(void)
{
    check_structure();
    check_against_model();
}

/* ---- operations -------------------------------------------------------- */

static CTX_TaskId rnd_task(void)  { return (rnd() & 1) ? Button_Task_ID : UI_Task_ID; }
static CTX_EventId rnd_event(void){ return (CTX_EventId)(1 + rnd() % 4); }

/* Mostly small values so that ties and short deltas are common, with
 * occasional large ones, including the 16-bit maximum. */
static CTX_EvTime rnd_time(void)
{
    switch (rnd() % 10) {
    case 0: case 1: case 2: case 3: return (CTX_EvTime)(rnd() % 6);
    case 4: case 5: case 6: case 7: return (CTX_EvTime)(rnd() % 100);
    case 8:                         return (CTX_EvTime)(rnd() % 1000);
    default:                        return (CTX_EvTime)(65535 - rnd() % 3);
    }
}

static void do_dispatch(void)
{
    ModelEv head = model[0];
    uint32_t wait = head.abs - now;
    int delaysBefore = mock_get_delay_call_count();

    mock_tasks_reset();
    ctx_processNextEvent();

    if (wait) {
        TEST_ASSERT_EQUAL_INT_MESSAGE(delaysBefore + 1, mock_get_delay_call_count(), where);
        TEST_ASSERT_EQUAL_UINT32_MESSAGE(wait, mock_get_last_delay_arg(), where);
    } else {
        TEST_ASSERT_EQUAL_INT_MESSAGE(delaysBefore, mock_get_delay_call_count(), where);
    }

    if (head.task == Button_Task_ID) {
        TEST_ASSERT_EQUAL_INT_MESSAGE(1, mock_button_task_call_count(), where);
        TEST_ASSERT_EQUAL_INT_MESSAGE(0, mock_ui_task_call_count(), where);
        TEST_ASSERT_EQUAL_UINT8_MESSAGE(head.event, mock_button_task_event(0), where);
    } else {
        TEST_ASSERT_EQUAL_INT_MESSAGE(1, mock_ui_task_call_count(), where);
        TEST_ASSERT_EQUAL_INT_MESSAGE(0, mock_button_task_call_count(), where);
        TEST_ASSERT_EQUAL_UINT8_MESSAGE(head.event, mock_ui_task_event(0), where);
    }

    now = head.abs;
    model_remove(0);
}

static void run_seed(uint32_t seed)
{
    rngState = seed * 2654435761u + 1;
    ctxInit();
    mock_tasks_reset();
    model_reset();

    for (int step = 0; step < NUM_STEPS; step++) {
        uint32_t r = rnd() % 100;

        if (r < 45) {                                           /* post */
            CTX_TaskId t = rnd_task();
            CTX_EventId e = rnd_event();
            CTX_EvTime d = rnd_time();
            bool expectOk = modelCount < CTX_QUEUE_LENGTH;
            snprintf(where, sizeof where, "seed %u step %d: post(%u,%u,%u) q=%d",
                     (unsigned)seed, step, t, e, d, modelCount);
            TEST_ASSERT_EQUAL_INT_MESSAGE(expectOk, ctxPostEvent(t, e, d), where);
            if (expectOk)
                model_post(t, e, d);
        } else if (r < 70) {                                    /* cancel */
            CTX_TaskId t = rnd_task();
            CTX_EventId e = rnd_event();
            snprintf(where, sizeof where, "seed %u step %d: cancel(%u,%u) q=%d",
                     (unsigned)seed, step, t, e, modelCount);
            bool expect = model_cancel(t, e);
            TEST_ASSERT_EQUAL_INT_MESSAGE(expect, ctxCancelEvent(t, e), where);
        } else if (modelCount > 0) {                            /* dispatch */
            snprintf(where, sizeof where, "seed %u step %d: dispatch q=%d",
                     (unsigned)seed, step, modelCount);
            do_dispatch();
        } else if (rnd() % 4 == 0) {                            /* empty: abort */
            int aborts = mock_get_abort_call_count();
            snprintf(where, sizeof where, "seed %u step %d: dispatch on empty queue",
                     (unsigned)seed, step);
            MOCK_EXPECT_ABORT( ctx_processNextEvent() );
            TEST_ASSERT_EQUAL_INT_MESSAGE(aborts + 1, mock_get_abort_call_count(), where);
        } else {
            continue;                                           /* nothing to do */
        }
        check_all();
    }
}

/* ---- tests ------------------------------------------------------------- */

void test_queue_model_random_operations(void)
{
    mock_set_delay_return(0xFFFF);      /* each wait is a single delay call */
    for (uint32_t seed = 1; seed <= NUM_SEEDS; seed++)
        run_seed(seed);
}

/* Filling, overflowing and draining repeatedly must neither leak nor
 * duplicate slots. */
void test_queue_model_fill_drain_cycles_do_not_leak(void)
{
    mock_set_delay_return(0xFFFF);
    ctxInit();
    mock_tasks_reset();
    model_reset();

    for (int cycle = 0; cycle < 50; cycle++) {
        snprintf(where, sizeof where, "cycle %d", cycle);

        for (int i = 0; i < CTX_QUEUE_LENGTH; i++) {
            TEST_ASSERT_TRUE_MESSAGE(ctxPostEvent(Button_Task_ID, (CTX_EventId)(i + 1),
                                                  (CTX_EvTime)(i % 5)), where);
            model_post(Button_Task_ID, (CTX_EventId)(i + 1), (CTX_EvTime)(i % 5));
        }
        TEST_ASSERT_FALSE_MESSAGE(ctxPostEvent(Button_Task_ID, 99, 0), where);   /* full */
        check_all();

        if (cycle & 1) {                          /* drain by cancelling */
            for (int i = CTX_QUEUE_LENGTH - 1; i >= 0; i--) {
                TEST_ASSERT_TRUE_MESSAGE(ctxCancelEvent(Button_Task_ID,
                                                        (CTX_EventId)(i + 1)), where);
                model_cancel(Button_Task_ID, (CTX_EventId)(i + 1));
                check_all();
            }
        } else {                                  /* drain by dispatching */
            while (modelCount > 0) {
                do_dispatch();
                check_all();
            }
        }
        TEST_ASSERT_EQUAL_INT_MESSAGE(CTX_QUEUE_END, ctx_waitingQ, where);
    }
}
