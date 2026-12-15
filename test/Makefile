CC = gcc
CFLAGS = -Wall -Wextra -g -I../inc -I. -Iunity -Imocks
COVFLAGS = --coverage -fprofile-arcs -ftest-coverage

# Source under test (from ../src/)
CTX_SRC = ../src/ctxData.c ../src/ctxInit.c ../src/ctxRun.c \
          ../src/ctxProcEv.c ../src/ctxWait.c \
          ../src/ctxCancelEvent.c ../src/ctxPostEvent.c

# Test infrastructure
UNITY_SRC = unity/unity.c
MOCK_SRC = mocks/mock_platform.c mocks/mock_tasks.c

# Test sources
UNIT_SRC = unit/test_ctxInit.c unit/test_ctxPostEvent.c \
           unit/test_ctxCancelEvent.c unit/test_ctxProcEv.c \
           unit/test_ctxWait.c
INTEG_SRC = integration/test_event_flow.c integration/test_timing.c \
            integration/test_queue_model.c

RUNNER_SRC = runners/all_tests.c

ALL_SRC = $(CTX_SRC) $(UNITY_SRC) $(MOCK_SRC) $(UNIT_SRC) $(INTEG_SRC) $(RUNNER_SRC)

.PHONY: test asan coverage clean

test: all_tests
	./all_tests

all_tests: $(ALL_SRC)
	$(CC) $(CFLAGS) $^ -o $@

# Build with AddressSanitizer/UBSan to catch out-of-bounds queue accesses
asan: CFLAGS += -fsanitize=address,undefined -fno-sanitize-recover=undefined -fno-omit-frame-pointer
asan: clean all_tests
	./all_tests

coverage: CFLAGS += $(COVFLAGS)
coverage: clean all_tests
	./all_tests
	@mkdir -p coverage
	lcov --capture --directory . --output-file coverage/lcov.info --rc branch_coverage=1 --ignore-errors empty
	genhtml coverage/lcov.info --output-directory coverage/html --branch-coverage
	@echo "Coverage report: coverage/html/index.html"

clean:
	rm -f all_tests
	rm -f *.gcno *.gcda ../src/*.gcno ../src/*.gcda
	rm -rf coverage/
