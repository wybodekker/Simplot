#include <simpltsy.h>
// __________ plaxfit __________

void plaxfit(float *x,
             float *y,
             int n,
             float dproc,
             float xl,
             float yl,
             char *xtext,
             char *ytext,
             char *text) {
   float xmin,xmax,ymin,ymax,dx,dy;
   int i;

   for (xmin=xmax=*x,ymin=ymax=*y,i=1;i<n;i++) {
      if (x[i]<xmin)
         xmin=x[i];
      else if (x[i]>xmax)
         xmax=x[i];
      if (y[i]<ymin)
         ymin=y[i];
      else if (y[i]>ymax)
         ymax=y[i];
   }
   dx = (xmax-xmin)*dproc/100;
   dy = (ymax-ymin)*dproc/100;
   plaxes(xmin-dx,ymin-dy,xmax+dx,ymax+dy,xl,yl,xtext,ytext,text);
}


// $Id$
