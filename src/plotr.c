#include <simpltsy.h>
// __________ plotr __________

void plotr(float xx,float yy,int ic) {
   extern float P_xpen,P_ypen;
   float x,y;

   P_pd(P_xpen,P_ypen,&x,&y);
   // converts virtual pen position to dit coordinates.
   plot(xx+x,yy+y,ic);
}


// $Id$
