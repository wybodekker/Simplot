// P_mp - convert millimeters (xx,yy) to plits (x,y)
#include <simpltsy.h>
void P_mp(float xx,float yy,float *x,float *y) {
   extern float P_xoff,P_yoff,P_ppmm;

   *x = xx*P_ppmm+P_xoff;
   *y = yy*P_ppmm+P_yoff;
}

// $Id$
