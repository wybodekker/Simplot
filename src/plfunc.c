#include <simpltsy.h>
// __________ plfunc __________

void plfunc(float (*func)(float fx),
            float xmin,
            float ymin,
            float xmax,
            float ymax,
            int ic) {
   extern float P_xcliplo,P_ycliplo,P_xcliphi,P_ycliphi;
   float xloold,yloold,xhiold,yhiold,dx,dk,dg,x1,y1,x2,y2,xm,tmp,d1,d2,x,dd;
   P_pd(P_xcliplo,P_ycliplo,&xloold,&yloold);
   P_pd(P_xcliphi,P_ycliphi,&xhiold,&yhiold);
   plclip(xmin,ymin,xmax,ymax);
   dx = .1;               // initially step x dx mm at a time
   dk = .2;               // if dy changes less than dk mm, then double dx
   dg = 1;                // if dy changes more than dg mm, then halve dx
   y1 = func(xmin);
   P_dp(xmin,y1,&x2,&y2);  // starting coordinates in plits
   P_dp(xmax,y1,&xm,&tmp); // xm = maximum x in plits. y-conversion not used
   P_p(x2,y2,UP);           // go to starting point
   d2 = 0;
L10:
   x1 = x2;
   y1 = y2;
   d1 = d2;                // remembers previous point
L20:
   x2 = MIN(x1+dx,xm);
   P_pd(x2,y1,&x,&tmp);      // x = next x in dits. y-conversion not used
   P_dp(x,func(x),&tmp,&y2); // y2 = next y in plits. x-conversion not used
   d2 = y2-y1;               // d2 is present dy, d1 is previous one
   dd = fabs(d2-d1);
   if (dd>=dg) {   // steps are too big: halve dx and try again
      if (dx>1) { // unless dx is already 1 plit or less; then plot anyway
         dx /= 2;
         d1 /= 2;
         goto L20;
      }
   } else if (dd<=dk) {  // steps were too small. float dx and continue
      dx *= 2;
      d1 *= 2;
   }
   P_p(x2,y2,ic);
   if (x2<xm)
      goto L10;

   plclip(xloold,yloold,xhiold,yhiold);
}

// $Id$
