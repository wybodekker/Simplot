#include <simpltsy.h>
// __________ plybar __________

void P_ybar(float v1,float v2) {
   plotr(0.,v2,DOWN);
   plotr(0.,v1-v2,DOWN);
   plotrm(-1.,0,DOWN);
   plotrm(2.,0,DOWN);
   plotrm(-1.,0.,DOWN);
   plotr(0.,-v1,DOWN);
}
void plybar(float v1,float v2) {
   P_ybar(v1,v2);
   P_ybar(-v1,-v2);
}

// $Id$
