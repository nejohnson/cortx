/* Mock platform functions for testing */
#ifndef MOCK_PLATFORM_H
#define MOCK_PLATFORM_H

#include "ctxAPI.h"

/* Reset all mock state - call in setUp() */
void mock_platform_reset(void);

/* _ctxSysDelay mock control */
void mock_set_delay_return(CTX_EvTime value);
int mock_get_delay_call_count(void);
CTX_EvTime mock_get_last_delay_arg(void);

/* _ctxSysAbort mock control */
int mock_get_abort_call_count(void);

#endif /* MOCK_PLATFORM_H */
