#include <simpltsy.h>
// __________ plot ____________

void plot(float xx,float yy,int ic) {
   float x,y;
   P_dp(xx,yy,&x,&y);        // converts from dits to plits.
   P_p(x,y,ic);
}


// $Id$
