#include <simplot.h>
int main() {
   float x=50;
   int i;
   plinit(PS,"pldot",A4,0,0,"","");
   for (i=0;i<17;i++) {
      x+=i+.5;
      pldot(x,50,i);
   }
   plframe(5,3);
   exit(0);
}
// $Id$
