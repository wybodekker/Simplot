#include <simpltsy.h>
// __________ plotm __________

void plotm(float x,float y,int ic) {
   extern float P_ppmm,P_xoff,P_yoff;
   P_p(x*P_ppmm+P_xoff,y*P_ppmm+P_yoff,ic);
}

// $Id$
