// P_pushi - save integer value on stack

#include <simpltsy.h>
void P_pushi(int value) {
   extern float *P_stackptr,*P_stackbottom;
   if (P_stackptr>P_stackbottom)
      P_err(23,""); // stack full
   *(P_stackptr++) = value;
}

// $Id$
