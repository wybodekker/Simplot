#include <simpltsy.h>
// __________ plotrm __________
// plot vector in mm

void plotrm(float x,float y,int ic) {
   extern float P_ppmm;
   P_plotr(x*P_ppmm,y*P_ppmm,ic);
}

// $Id$
