#include <simpltsy.h>
// __________ plotrm3 __________

void plotrm3(float x,float y,float z,int ic) {
   extern float P_xpen3,P_ypen3,P_zpen3;
   plotm3(P_xpen3+x,P_ypen3+y,P_zpen3+z,ic);
}

// $Id$
