#include <simpltsy.h>
// __________ plmvorg ____________

void plmvorg(float xx,float yy) {
   float x,y;
   extern float P_xoff,P_yoff;
   P_dp(xx,yy,&x,&y);        // converts from dits to plits.
   P_xoff=x;
   P_yoff=y;
   P_p(x,y,UP);
}

// $Id$
