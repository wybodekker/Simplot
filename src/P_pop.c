// P_pop - return float value from stack

#include <simpltsy.h>
float P_pop() {
   extern float *P_stackptr,*P_stacktop;
   if (--P_stackptr<P_stacktop)
      P_err(28,""); // stack underflow
   return *P_stackptr;
}

// $Id$
