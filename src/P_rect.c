// __________ P_rect __________

#include <simplot.h>
void P_rect(float x1,
            float y1,
            float x2,
            float y2,
            void (*d_or_m2p)(float,float,float *,float *)
           ) {
   extern int P_driver,P_border,P_fill;
   extern float P_ysize;
   extern FILE *P_file;
   extern float P_red_fill,P_green_fill,P_blue_fill;
   extern float P_red,P_green,P_blue;
   float r,g,b;
   float x,y,dx,dy;
#ifdef linux

   extern Display *P_display;
   extern XID     P_win;
   extern GC      P_gc;
#endif

   P_update(); // update linewidth
   if (d_or_m2p) {
      d_or_m2p(x1,y1,&x,&y);
      d_or_m2p(x2,y2,&dx,&dy);
   } else {
      x=x1;
      dx=x2;
      y=y1;
      dy=y2;
   }
   P_winupd(x,y);
   P_winupd(dx,dy);
   if (x>dx)
      P_swap(&x,&dx);
   if (y>dy)
      P_swap(&y,&dy);
   dx=MAX(1,dx-x);	// plot at least one plit, we see noting otherwise
   dy=MAX(1,dy-y);
   if (P_fill) {
      r=P_red;
      g=P_green;
      b=P_blue;
      plcolor(P_red_fill,P_green_fill,P_blue_fill);

      switch(P_driver) {
         case PS:
            fprintf(P_file,"\n%g %g %g %g rectfill ",x,y,dx,dy);
            break;
#ifdef linux

         case X:
            XFillRectangle(P_display,P_win,P_gc,ROUND(x),ROUND(P_ysize-y-dy),ROUND(dx),ROUND(dy));
            break;
#endif

      }
      plcolor(r,g,b);
   }
   if (P_border) {
      switch(P_driver) {
         case PS:
            fprintf(P_file,"s ss\n%g %g %g %g rectstroke ",x,y,dx,dy);
            break;
         case X:
#ifdef linux

            XDrawRectangle(P_display,P_win,P_gc,(int)x,(int)(P_ysize-y-dy),(int)dx,(int)dy);
#endif

            break;
      }
   }
}


// $Id$
