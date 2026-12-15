/* The chunked clock-driven port for narrow counters, as given in the Porting
 * guide ("Counter Width and Wrap-Around").  The function body below is a copy
 * of the documented example (renamed so it does not clash with the mock
 * ctxSysDelay), driven by a simulated 16-bit counter.  If the guide changes,
 * change this too. */
#include <stdint.h>
#include "unity.h"
#include "cortx.h"

#define CHUNK 32767u

static uint16_t clk;                /* simulated free-running counter */
static uint16_t deadline;
static unsigned long waited;        /* total ticks slept */

static uint16_t ticks(void) { return clk; }
static void sleep_until_interrupt(void) { clk++; waited++; }

static CTX_EvTime narrow_delay(CTX_EvTime t)
{
    CTX_EvTime left = t;

    while (left != 0)
    {
        uint16_t step = (left > CHUNK) ? CHUNK : left;

        deadline += step;
        while ((uint16_t)(ticks() - deadline) >= 0x8000u)
            sleep_until_interrupt();
        left -= step;
    }
    return t;
}

static void start_at(uint16_t t0)
{
    clk = deadline = t0;
    waited = 0;
}

/* Waits of every size, including >= half range, starting close to wrap, wait
 * exactly the requested total and return t. */
void test_narrow_port_waits_exact_total_across_wrap(void)
{
    static const CTX_EvTime ts[] = {65535, 1, 40000, 0, 32768, 32767, 100, 65535};
    unsigned long want = 0;

    start_at(60000);
    for (unsigned i = 0; i < sizeof ts / sizeof ts[0]; i++)
    {
        want += ts[i];
        TEST_ASSERT_EQUAL_UINT16(ts[i], narrow_delay(ts[i]));
        TEST_ASSERT_EQUAL_UINT32(want, waited);
    }
}

/* A late system (clock already past the deadline) returns without sleeping,
 * and the schedule is not shifted: the next wait ends on the original grid. */
void test_narrow_port_late_returns_immediately_and_keeps_schedule(void)
{
    start_at(65500);
    clk = (uint16_t)(clk + 200);            /* 200 ticks late, across wrap */
    narrow_delay(100);                      /* deadline already passed */
    TEST_ASSERT_EQUAL_UINT32(0, waited);
    narrow_delay(300);                      /* due 400 after start; now at 200 */
    TEST_ASSERT_EQUAL_UINT16((uint16_t)(65500 + 400), clk);
}
