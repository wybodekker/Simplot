#include <simplot.h>

void pldraw(void) {
   plcolor(OliveDrab);
   plmess("plfill\n");
   if (plget(PLOTTER)==X) {
      plcolor(Magenta);
      plu(-5,-5);
      plformat(0.5,-.5,"Type q to quit");
   }
   plcolor(Black);
   plfcolor(Salmon);
   plrect(0,0,70,70);
   plfcolor(LightBlue);
   plrect(40,40,80,80);
   plset(PENDIA,1);
   plfcolor(Gold);
   plcolor(OliveDrab);
   plarc(35,35,20,0,-360,DOWN);
   plarc(35,35,10,0,360,DOWN);
   plfill();
   plframe(5,3);
}

int main(int argc,char *argv[]) { // without an argument, make a PS file and quit; use X otherwise
   plinit(argc==1 ? PS : X,"plfill",100,100,15,15,"","");
   plset(HEIGHT,4);
   plset(PENDIA,2);
   plset(RECTFILL,TRUE);
   plloop();
   exit(0);
}
// $Id$
