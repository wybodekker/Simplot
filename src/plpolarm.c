#include <simpltsy.h>
// __________ plpolarm __________
// plot vector of length <size> in millimeters in direction <angle> degrees

void plpolarm(float size,float angle,int pen) {
   angle*=Deg2Rad;
   plotrm(size*cos(angle),size*sin(angle),pen);
}

// $Id$
