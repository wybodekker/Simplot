#include <simpltsy.h>
//  __________ plbox __________

void plbox(float xmin,float ymin, float xmax,float ymax,float r) {
   extern float P_ppmm,P_sx,P_sy;
   float rx,ry,dx,dy;

   if (P_ppmm==0)
      P_err(11,"");
   rx=r*P_ppmm/P_sx;
   ry=r*P_ppmm/P_sy;
   dx=xmax-xmin-rx*2;
   dy=ymax-ymin-ry*2;
   plot(xmax-rx,ymax,UP);
   plotr(-dx,  0,DOWN);
   plarcrm(0,-r,90,DOWN);
   plotr(  0,-dy,DOWN);
   plarcrm( r,0,90,DOWN);
   plotr( dx,  0,DOWN);
   plarcrm(0, r,90,DOWN);
   plotr(  0, dy,DOWN);
   plarcrm(-r,0,90,DOWN);
}

// $Id$
