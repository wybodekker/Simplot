#include <simpltsy.h>
void plpie(float *v,
           int n,
           string_16 *label,
           float r,
           float x,
           float y,
           char *toptext,
           float topfac,
           char *bottomtext,
           float bottomfac) {
   int i,j;
   float sum=0,ang=0,angmid,arc,h;
   struct {
      short a;
      short x;
      short y;
   }
   pos[]={
            { 30, 5, 0},
            { 80, 5, 5},
            {100, 0, 5},
            {150,-5, 5},
            {210,-5, 0},
            {260,-5,-5},
            {280, 0,-5},
            {330, 5,-5},
            {360, 5, 0}
         };

   for (i=0;i<n;i++)
      sum+=v[i];
   for (i=0;i<n;i++) {
      arc=v[i]*360/sum;
      plarc(x,y,r,ang,arc,DOWN);
      plot(x,y,DOWN);
      plarc(x,y,r,ang,arc/2,UP);
      angmid=ang+arc/2;
      j=0;
      while (angmid>pos[j].a)
         j++;
      plpolar(r*.1,angmid,DOWN);
      plformat(pos[j].x/10.,pos[j].y/10.,label[i]);
      plpolar(-r*.3,angmid,UP);
      plformat(0,0,"%0.0f%%",arc/3.6);
      ang+=arc;
   }
   h=plget(HEIGHT);
   plot(x,y+r*1.1+h*3,UP);
   plset(HEIGHT,h*topfac);
   plformat(0,.5,toptext);

   plot(x,y-r*1.1-h*3,UP);
   plset(HEIGHT,h*bottomfac);
   plformat(0,-.5,bottomtext);
}

// $Id$
