// P_push - save float value on stack

#include <simpltsy.h>
void P_push(float value) {
   extern float *P_stackptr,*P_stackbottom;
   if (P_stackptr>P_stackbottom)
      P_err(23,""); // stack full
   *(P_stackptr++) = value;
}

// $Id$
