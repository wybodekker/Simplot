#include <simpltsy.h>
// __________ P_pd ___________
// converts coordinates (xx,yy) from plits to (x,y) in dits

void P_pd(float xx,float yy,float *x,float *y) {
   extern int P_xlog,P_ylog;
   extern float P_sx,P_sy,P_xcos,P_xoff,P_xorig,P_xsin,P_ycos,P_yoff,P_yorig,P_ysin;
   float sinyx,rmax;

   rmax = log10(TINY);
   sinyx = P_xcos*P_ysin-P_ycos*P_xsin;        // sin(P_yangle-P_xangle)
   *x = ((xx-P_xoff)*P_ysin-(yy-P_yoff)*P_ycos)/(sinyx*P_sx)+P_xorig;
   *y = ((yy-P_yoff)*P_xcos-(xx-P_xoff)*P_xsin)/(sinyx*P_sy)+P_yorig;
   if (P_xlog>0)
      *x = pow(10.,MIN(MAX(rmax,*x),-rmax));
   if (P_ylog>0)
      *y = pow(10.,MIN(MAX(rmax,*y),-rmax));
}


// $Id$
