// P_dp - convert dits (xx,yy) to plits (x,y)
#include <simpltsy.h>
void P_dp(float xx,float yy,float *x,float *y) {
   extern int P_xlog,P_ylog;
   extern float P_sx,P_sy,P_xcos,P_xoff,P_xorig,P_xsin,P_ycos,P_yoff,
      P_yorig,P_ysin;

   if (P_xlog>0)
      xx = log10(MAX(xx,TINY));
   if (P_ylog>0)
      yy = log10(MAX(yy,TINY));
   xx = (xx-P_xorig)*P_sx;
   yy = (yy-P_yorig)*P_sy;
   *x = xx*P_xcos+yy*P_ycos+P_xoff;
   *y = xx*P_xsin+yy*P_ysin+P_yoff;
}

// $Id$
