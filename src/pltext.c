#include <simpltsy.h>
// __________ pltext __________

void pltext(char *s) {
   extern float P_angle;
   plformat(.5,.5,s);
   plpolarm(plsize(s),P_angle,UP);
}

// $Id$
