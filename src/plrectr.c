#include <simpltsy.h>
// __________ plrectr _____________

void plrectr(float dx,float dy) {
   extern float P_xpen,P_ypen;
   float x,y;

   P_pd(P_xpen,P_ypen,&x,&y);
   P_rect(x,y,x+dx,y+dy,P_dp);
}

// $Id$
