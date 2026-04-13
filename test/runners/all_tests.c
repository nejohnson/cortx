/* Main test runner for CoRTX */
#include "unity.h"
#include "mock_platform.h"

extern void mock_tasks_reset(void);

void setUp(void) {
    mock_platform_reset();
    mock_tasks_reset();
}

void tearDown(void) {
}

int main(void) {
    UNITY_BEGIN();

    /* ctxInit tests */
    extern void test_ctxInit_sets_waiting_queue_empty(void);
    extern void test_ctxInit_sets_free_queue_to_zero(void);
    extern void test_ctxInit_links_free_list(void);
    extern void test_ctxInit_calls_all_tasks_with_init(void);

    RUN_TEST(test_ctxInit_sets_waiting_queue_empty);
    RUN_TEST(test_ctxInit_sets_free_queue_to_zero);
    RUN_TEST(test_ctxInit_links_free_list);
    RUN_TEST(test_ctxInit_calls_all_tasks_with_init);

    return UNITY_END();
}
