#include <simpltsy.h>
// __________ plsymbol ___________

void plsymbol(int ascii) {
   static char text[2]={0,0};
   extern int P_center;
   float shift=(1-P_center)/2.;
   *text=ascii;
   plformat(shift,shift,text);
}

// $Id$
