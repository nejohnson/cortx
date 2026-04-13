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

    /* Tests will be added as they are implemented */

    return UNITY_END();
}
