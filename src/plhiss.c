#include <simpltsy.h>
// __________ plhiss __________

void plhiss(float *x,
            float *y,
            int n,
            int type,
            int baseline,
            float ybase,
            int iccont,
            float ang,
            float dis,
            int icshad) {
   int i,j;
   float xx[4],yy[4];

   yy[0] = ybase;
   yy[1] = yy[0];
   yy[3] = yy[0];

   // type = 2 = STICKS
   // type = 3 = ENVELOPE
   // type = 4 = BARS

   // check for ascending x:
   for (i=1;i<n;i++)
      if (x[i]<x[i-1])
         P_err(25,"");

   i = 0;
   j = n-1;

   do {
      yy[2] = y[i];
      if (type==STICKS)
         j = n;
      else {
         xx[2] = x[i+1];
         xx[3] = xx[2];
         if (type==ENVELOPE)
            yy[0] = yy[1];
         else if (type!=BARS)
            P_err(16,P_nu2str(type));
      }
      xx[0] = x[i];
      xx[1] = xx[0];
      yy[1] = yy[2];
      plpline(xx,yy,type,"",iccont);
      yy[0] = yy[3];
      if (dis!=0 && type!=STICKS)
         plshade(xx,yy,4,ang,dis,icshad);
      i++;
   } while (i<j);

   plot(xx[2],yy[2],UP);
   if (type==3)
      plot(x[n-1],yy[3],iccont);
   plot(x[n-1],yy[3],UP);
   if (baseline)
      plot(x[0],yy[3],iccont);
}

// $Id$
