// P_popi - return integer value from stack

#include <simpltsy.h>
int P_popi() {
   extern float *P_stackptr,*P_stacktop;
   if (--P_stackptr<P_stacktop)
      P_err(28,""); // stack underflow
   return (int)(*P_stackptr);
}

// $Id$
