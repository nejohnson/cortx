INCLUDE=-I. -I../../inc
CFLAGS ?= -Wall -Wextra
CTX_SRC = ../ctxData.c \
          ../ctxInit.c ../ctxRun.c \
          ../ctxProcEv.c  ../ctxWait.c \
          ../ctxCancelEvent.c  ../ctxPostEvent.c
SRC = main.c
HEADERS = $(wildcard ../../inc/*.h ../../inc/*.inc)

.PHONY: clean

testapp: $(CTX_SRC) $(SRC) $(HEADERS)
	$(CC) $(CFLAGS) $(INCLUDE) -g $(filter %.c,$^) -o $@

clean:
	rm -f testapp
