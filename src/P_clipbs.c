#include <simplot.h>
void P_clipbs(void)
// given the clipping limits in P_[xy]clip{lo,hi} actually set the clipping window
{
   extern float P_xcliplo,P_xcliphi,P_ycliplo,P_ycliphi;
   extern float P_ysize,P_xpen,P_ypen;
   extern int P_driver;
   extern FILE *P_file;
   float dx,dy,dx0,dy0;
#ifdef linux

   XRectangle rec[1];
   extern Display *P_display;
   extern GC      P_gc;
#endif

   P_update();
   switch(P_driver) {
      case PS:
         dx0=P_xpen-P_xcliplo;
         dy0=P_ypen-P_ycliplo;
         dx=P_xcliphi-P_xcliplo;
         dy=P_ycliphi-P_ycliplo;
         fprintf(P_file,
                 "s initclip %g %g u %g 0 d 0 %g d %g 0 d 0 %g d clip "
                 "currentpoint newpath moveto %g %g u ",
                 -dx0,-dy0,dx,dy,-dx,-dy,dx0,dy0);
         break;
#ifdef linux

      case X:
         rec->x=(short)(P_xcliplo-.5);
         rec->y=(short)(P_ysize-(P_ycliphi+.5));
         rec->width=(short)(P_xcliphi+1-rec->x);
         rec->height=(short)(P_ycliphi-P_ycliplo+2);
         XSetClipRectangles(P_display,P_gc,0,0,rec,1,Unsorted);
#endif

   }
}

// $Id$
