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

    /* ctxPostEvent tests */
    extern void test_ctxPostEvent_to_empty_queue(void);
    extern void test_ctxPostEvent_immediate_goes_to_front(void);
    extern void test_ctxPostEvent_ordered_by_time(void);
    extern void test_ctxPostEvent_delta_encoding(void);
    extern void test_ctxPostEvent_adjusts_successor_delta(void);
    extern void test_ctxPostEvent_full_queue_returns_false(void);
    extern void test_ctxPostEvent_consumes_free_slot(void);
    extern void test_ctxPostEvent_invalid_task_aborts(void);
    extern void test_ctxPostEvent_last_valid_task_accepted(void);

    RUN_TEST(test_ctxPostEvent_to_empty_queue);
    RUN_TEST(test_ctxPostEvent_immediate_goes_to_front);
    RUN_TEST(test_ctxPostEvent_ordered_by_time);
    RUN_TEST(test_ctxPostEvent_delta_encoding);
    RUN_TEST(test_ctxPostEvent_adjusts_successor_delta);
    RUN_TEST(test_ctxPostEvent_full_queue_returns_false);
    RUN_TEST(test_ctxPostEvent_consumes_free_slot);
    RUN_TEST(test_ctxPostEvent_invalid_task_aborts);
    RUN_TEST(test_ctxPostEvent_last_valid_task_accepted);

    /* ctxCancelEvent tests */
    extern void test_ctxCancelEvent_head(void);
    extern void test_ctxCancelEvent_middle(void);
    extern void test_ctxCancelEvent_tail(void);
    extern void test_ctxCancelEvent_nonexistent_returns_false(void);
    extern void test_ctxCancelEvent_empty_queue_returns_false(void);
    extern void test_ctxCancelEvent_returns_to_free_list(void);
    extern void test_ctxCancelEvent_deep_in_queue(void);
    extern void test_ctxCancelEvent_adjusts_successor_delta(void);
    extern void test_ctxCancelEvent_tail_leaves_predecessor_delta(void);
    extern void test_ctxCancelEvent_head_successor_absorbs_delta(void);
    extern void test_ctxCancelEvent_sole_event_empties_queue(void);

    RUN_TEST(test_ctxCancelEvent_head);
    RUN_TEST(test_ctxCancelEvent_middle);
    RUN_TEST(test_ctxCancelEvent_tail);
    RUN_TEST(test_ctxCancelEvent_nonexistent_returns_false);
    RUN_TEST(test_ctxCancelEvent_empty_queue_returns_false);
    RUN_TEST(test_ctxCancelEvent_returns_to_free_list);
    RUN_TEST(test_ctxCancelEvent_deep_in_queue);
    RUN_TEST(test_ctxCancelEvent_adjusts_successor_delta);
    RUN_TEST(test_ctxCancelEvent_tail_leaves_predecessor_delta);
    RUN_TEST(test_ctxCancelEvent_head_successor_absorbs_delta);
    RUN_TEST(test_ctxCancelEvent_sole_event_empties_queue);

    /* ctxProcEv tests */
    extern void test_ctxProcEv_dispatches_to_correct_task(void);
    extern void test_ctxProcEv_passes_correct_event_id(void);
    extern void test_ctxProcEv_removes_event_from_queue(void);
    extern void test_ctxProcEv_empty_queue_calls_abort(void);
    extern void test_ctxProcEv_waits_for_event_time(void);

    RUN_TEST(test_ctxProcEv_dispatches_to_correct_task);
    RUN_TEST(test_ctxProcEv_passes_correct_event_id);
    RUN_TEST(test_ctxProcEv_removes_event_from_queue);
    RUN_TEST(test_ctxProcEv_empty_queue_calls_abort);
    RUN_TEST(test_ctxProcEv_waits_for_event_time);

    /* ctxWait tests */
    extern void test_ctxWait_zero_returns_immediately(void);
    extern void test_ctxWait_single_delay(void);
    extern void test_ctxWait_loops_until_complete(void);
    extern void test_ctxWait_handles_overshoot(void);

    RUN_TEST(test_ctxWait_zero_returns_immediately);
    RUN_TEST(test_ctxWait_single_delay);
    RUN_TEST(test_ctxWait_loops_until_complete);
    RUN_TEST(test_ctxWait_handles_overshoot);

    /* Integration: event_flow tests */
    extern void test_event_flow_post_process_receive(void);
    extern void test_event_flow_self_posting_task(void);
    extern void test_event_flow_cross_task_posting(void);
    extern void test_event_flow_post_during_handler(void);
    extern void test_event_flow_multiple_tasks_interleaved(void);

    RUN_TEST(test_event_flow_post_process_receive);
    RUN_TEST(test_event_flow_self_posting_task);
    RUN_TEST(test_event_flow_cross_task_posting);
    RUN_TEST(test_event_flow_post_during_handler);
    RUN_TEST(test_event_flow_multiple_tasks_interleaved);

    /* Integration: timing tests */
    extern void test_timing_out_of_order_insertion(void);
    extern void test_timing_immediate_jumps_queue(void);
    extern void test_timing_delta_chain_integrity(void);
    extern void test_timing_cancel_preserves_deltas(void);
    extern void test_timing_same_time_fifo(void);
    extern void test_timing_zero_delay_vs_immediate(void);
    extern void test_timing_cancel_middle_keeps_absolute_times(void);
    extern void test_timing_dispatch_does_not_delay_successor(void);

    RUN_TEST(test_timing_out_of_order_insertion);
    RUN_TEST(test_timing_immediate_jumps_queue);
    RUN_TEST(test_timing_delta_chain_integrity);
    RUN_TEST(test_timing_cancel_preserves_deltas);
    RUN_TEST(test_timing_same_time_fifo);
    RUN_TEST(test_timing_zero_delay_vs_immediate);
    RUN_TEST(test_timing_cancel_middle_keeps_absolute_times);
    RUN_TEST(test_timing_dispatch_does_not_delay_successor);

    /* Integration: model-based queue tests */
    extern void test_queue_model_random_operations(void);
    extern void test_queue_model_fill_drain_cycles_do_not_leak(void);

    RUN_TEST(test_queue_model_random_operations);
    RUN_TEST(test_queue_model_fill_drain_cycles_do_not_leak);

    /* Integration: port time-base tests */
    extern void test_narrow_port_waits_exact_total_across_wrap(void);
    extern void test_narrow_port_late_returns_immediately_and_keeps_schedule(void);
    extern void test_port_pure_delay_drifts_by_handler_time(void);
    extern void test_port_clock_driven_does_not_drift(void);
    extern void test_port_clock_driven_recovers_from_overrun(void);
    extern void test_port_returning_elapsed_time_breaks_timing(void);

    RUN_TEST(test_narrow_port_waits_exact_total_across_wrap);
    RUN_TEST(test_narrow_port_late_returns_immediately_and_keeps_schedule);
    RUN_TEST(test_port_pure_delay_drifts_by_handler_time);
    RUN_TEST(test_port_clock_driven_does_not_drift);
    RUN_TEST(test_port_clock_driven_recovers_from_overrun);
    RUN_TEST(test_port_returning_elapsed_time_breaks_timing);

    return UNITY_END();
}
