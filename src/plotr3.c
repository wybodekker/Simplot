#include <simpltsy.h>
// __________ plotr3 ___________

void plotr3(float x,float y,float z,int ic) {
   extern float P_xscale,P_yscale,P_zscale;
   plotrm3(x*P_xscale,y*P_yscale,z*P_zscale,ic);
}


// $Id$
