#include <simpltsy.h>
// __________ plmvorgm __________

void plmvorgm(float x,float y) {
   extern float P_ppmm,P_xoff,P_yoff;
   P_xoff+=x*P_ppmm;
   P_yoff+=y*P_ppmm;
   P_p(P_xoff,P_yoff,UP);
}


// $Id$
