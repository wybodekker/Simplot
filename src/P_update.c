#include <simplot.h>
#define TRUNC(x) (MAX(MIN(x,32767),-32767))
void P_update(void) {
   extern int P_driver,P_curdash,P_style,P_last_style,P_dashing;
   extern int P_dxup,P_dyup;
   extern FILE *P_file;
   extern float P_pndia_actual,P_pndia,P_dashplits;
   extern int P_exc,P_excplus,P_excmin;
#ifdef linux

   extern Display *P_display;
   extern GC      P_gc;
   extern float P_capstyle,P_joinstyle;
   extern float P_capstyle_actual,P_joinstyle_actual;
#endif

   static float dash_list[4];
   static char idash_list[4];
   float dashplits;
   int i,j;

   // write out any accumulated pen up moves
   if (P_dxup || P_dyup) {
      switch(P_driver) {
         case PS:
            if (P_exc) {
               if (P_excplus>0)
                  fprintf(P_file,"\n0 %d d ",P_excplus);
               fprintf(P_file,"\n0 %d d ",P_excmin-P_excplus);
               if (P_exc-P_excmin)
                  fprintf(P_file,"\n0 %d d ",P_exc-P_excmin);
               P_exc=P_excplus=P_excmin=0;
            }
            fprintf(P_file,"\n%d %d u ",P_dxup,P_dyup);
            break;
      }
      P_dxup=P_dyup=0;
   }
   // update the linewidth if necessary
   if (P_pndia!=P_pndia_actual)
      switch(P_driver) {
         case PS:
            fprintf(P_file,"s %g l ",P_pndia);
            break;
#ifdef linux

         case X:
            XSetLineAttributes(P_display,P_gc,(int)P_pndia,
                               P_dashing ? LineOnOffDash : LineSolid,
                               (int)P_capstyle,
                               (int)P_joinstyle);
#endif

      }
   P_pndia_actual=P_pndia;
   // update the linecap if necessary
   if (P_capstyle!=P_capstyle_actual)
      switch(P_driver) {
         case PS:
            // this should be changed as we suppose here that capstyle in PostScript
            // is same as in X, minus 1
            fprintf(P_file,"s %g setlinecap ",P_capstyle-1);
            break;
#ifdef linux

         case X:
            XSetLineAttributes(P_display,P_gc,(int)P_pndia,
                               P_dashing ? LineOnOffDash : LineSolid,
                               (int)P_capstyle,
                               (int)P_joinstyle);
#endif

      }
   P_capstyle_actual = P_capstyle;
   // update the linejoin if necessary
   if (P_joinstyle!=P_joinstyle_actual)
      switch(P_driver) {
         case PS:
            // this should be changed as we suppose here that joinstyle in PostScript
            // is same as in X
            fprintf(P_file,"s %g setlinejoin ",P_joinstyle);
            break;
#ifdef linux

         case X:
            XSetLineAttributes(P_display,P_gc,(int)P_pndia,
                               P_dashing ? LineOnOffDash : LineSolid,
                               (int)P_capstyle,
                               (int)P_joinstyle);
#endif

      }
   P_joinstyle_actual = P_joinstyle;
   if (P_style==P_last_style)
      return;
   if (P_style==DOWN)    // if we want to stop dashing
   { switch(P_driver) {
         case PS:
            fprintf(P_file,"s ss ");
            break;
#ifdef linux

         case X:
            XSetLineAttributes(P_display,P_gc,(int)P_pndia,LineSolid,(int)P_capstyle,(int)P_joinstyle);
            break;
#endif

      }
      P_dashing=FALSE;
   } else {
      if (P_style!=P_curdash)     // if its pattern differs from previous
      { j=P_style;                // then recalculate dash_list
         if (P_style) {
            dashplits=j>10000 ? P_dashplits/10 : P_dashplits;
            // an extra leading 1 is equivalent to a temporary plset(DASHUNIT,.1);
            for (i=3;i>=0;i--) {
               dash_list[i]=(j%10)*dashplits;
               idash_list[i]=(char)MAX(1,dash_list[i]+.5); // only used for X
               j/=10;
            }
         }
         P_curdash=P_style;
#ifdef linux

         if (P_driver==X)
            XSetDashes(P_display,P_gc,0,idash_list,4);
#endif

      }
      switch(P_driver) {
         case PS:
            if (P_style!=P_last_style)
               fprintf(P_file,"s [%.0f %.0f %.0f %.0f] sd ",
                       dash_list[0],
                       dash_list[1],
                       dash_list[2],
                       dash_list[3]);
            break;
#ifdef linux

         case X:
            XSetLineAttributes(P_display,
                               P_gc,
                               (unsigned)P_pndia,
                               LineOnOffDash,
                               (int)P_capstyle,
                               (int)P_joinstyle);
#endif

      }
      P_dashing=TRUE;
   }
   P_last_style=P_style;
}

// $Id$
