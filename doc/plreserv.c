#include <simplot.h>
int main() {
   int i;
   plinit(PS,"plreserv2",A4,50,50,"","");

   plsave(); // save current origin etcetera
   plclip(0,0,160,160);
   for (i=0;i<9;i++) {
      plreserv(30,20,50);
      pldot(0,0,0);
      plframe(20,2);
      plframe(-1,0);
   }
   plunsave(); // restore original origin etcetera
   plformat(0,0,"X"); // mark origin
   plunclip();
   plrect(0,0,160,160); // plot clipping window
   exit(0);
}
// $Id$
