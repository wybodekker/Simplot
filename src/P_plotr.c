#include <simpltsy.h>
// __________ P_plotr __________
// plot vector in plits

void P_plotr(float x,float y,int ic) {
   extern float P_xpen,P_ypen;
   P_p(P_xpen+x,P_ypen+y,ic);
}

// $Id$
