#include <simplot.h>
#define TRUNC(x) ((int)(MAX(MIN(x,32767),-32767)))
// Apparently somewhere in X values are converted to short so that
// excursions out of the canvas by more than 32767 pixels lead to overflow
// this does'nt work with MAXINT and MININT!
// Linux has MAXSHORT and MINSHORT, but Borland Turbo C doesn't have those

void P_p(float x, float y, int style)  	       // move to (x,y) in plits
{ extern int P_driver,P_point;
   extern float P_xpen,P_ypen,P_ysize;
   extern float P_pndia,P_dashplits,P_ybboxhi;
   extern FILE *P_file;
   int dx,dy;
   extern int P_style,P_dxup,P_dyup,P_xbas0,P_ybas0; // must be extern for (re)initialization by plinit
   static int n=0;
#ifdef linux

   extern Display *P_display;
   extern XID  	 P_win;
   extern GC      P_gc;
#endif

   if (P_dashplits==0)
      P_err(11,"");	// check if plinit was called
   P_xpen = x;
   P_ypen = y;
   dx = ROUND(P_xpen)-P_xbas0;
   dy = ROUND(P_ypen)-P_ybas0;
   if (!P_point && !dx && !dy)
      return; // dont plot zero vectors unless
   // pldot is active

   P_winupd(x,y); 	      // even with pen up moves. plformat uses
   // this to update the extremes of the plot

   if (style==UP)	      // pen UP moves are accumulated
   { P_dxup+=dx;
      P_dyup+=dy;
      P_xbas0+=dx;
      P_ybas0+=dy;
      return;
   }

   // we are now really going to plot something, so check if the linewidth
   // needed matches the actual linewidth. If set, set it.
   // We do this here because otherwise we would have to make pldot a lot slower

   P_style=style;
   P_update(); // execute accumulated P_dxup,P_dyup and update
   // linestyle and linewidth

   switch(P_driver) {
      case PS:
         fprintf(P_file,"\n%d %d d ",dx,dy);
         n++;
         if (n>10000) {
            fprintf(P_file,"s\n");
            n=0;
         }
         break;
      case X: {
            if (dx || dy || P_pndia>1)
#ifdef linux

               XDrawLine(P_display,P_win,P_gc,
                         TRUNC(P_xbas0),
                         TRUNC(P_ysize-P_ybas0),
                         TRUNC(P_xbas0+dx),
                         TRUNC(P_ysize-P_ybas0-dy)
                        );
            else	// XDrawPoint is much faster
               XDrawPoint(P_display,P_win,P_gc,
                          TRUNC(P_xbas0),
                          TRUNC(P_ysize-P_ybas0)
                         );
#endif

         }
         break;
   }
   P_xbas0+=dx;
   P_ybas0+=dy;
}

// $Id$
