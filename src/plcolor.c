// __________ plcolor ___________

#include <simplot.h>
void plcolor(float red, float green, float blue) {
   extern int P_driver;
   extern FILE *P_file;
   extern float P_red,P_green,P_blue;
#ifdef linux

   extern Display  *P_display;
   extern GC P_gc;
   extern Colormap P_colormap;
   XColor color={0,0,0,0,0,0};
   extern int P_mode;
#endif

   // note: if we are running X we cannot just return if the color has'nt
   // changed, because P_mode may have changed

   switch(P_driver) {
#ifdef linux
      case X:
         color.red=  (unsigned short)((P_mode==GXxor ? 1-red   : red  )*65535);
         color.green=(unsigned short)((P_mode==GXxor ? 1-green : green)*65535);
         color.blue= (unsigned short)((P_mode==GXxor ? 1-blue  : blue )*65535);
         XAllocColor(P_display,P_colormap,&color);
         XSetForeground(P_display,P_gc,color.pixel);
         break;
#endif

      case PS:
         if (red==P_red && green==P_green && blue==P_blue)
            return;
         fprintf(P_file,"s %g %g %g setrgbcolor ",red,green,blue);
         break;
   }
   P_red=red;
   P_green=green;
   P_blue=blue; // remember current color
}


// $Id$
