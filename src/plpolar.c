#include <simpltsy.h>
// __________ plpolar __________
// plot vector of length <size> in direction <angle> degrees

void plpolar(float size,float angle,int pen) {
   angle*=Deg2Rad;
   plotr(size*cos(angle),size*sin(angle),pen);
}

// $Id$
