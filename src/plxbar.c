#include <simpltsy.h>
// __________ plxbar __________

void P_xbar(float v1,float v2) {
   plotr(v2,0.,DOWN);
   plotr(v1-v2,0.,DOWN);
   plotrm(0,-1.,DOWN);
   plotrm(0,2.,DOWN);
   plotrm(0.,-1.,DOWN);
   plotr(-v1,0.,DOWN);
}
void plxbar(float v1,float v2) {
   P_xbar(v1,v2);
   P_xbar(-v1,-v2);
}

// $Id$
