/* CoRTX :: Copyright (c) 2024-2025, Neil Johnson */
#include "cortx.h"

void ctxRun(void)
{
   while(1)
      ctx_processNextEvent();
}
