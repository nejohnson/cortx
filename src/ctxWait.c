/* CoRTX :: Copyright (c) 2024-2025, Neil Johnson */
#include "cortx.h"

void ctx_wait(CTX_EvTime t)
{
   while (t)
   {
     CTX_EvTime n = ctxSysDelay(t);
     if (n < t)
        t -= n;
     else
        t = 0;
   }
}
