// P_arc - plot arc for plarc or plarcm
// does not yet use Xlib / PostScript functions, because
// PostScript would need different scalings in x- and y-directions, but
// Simplot does the scaling internally

#include <simpltsy.h>
void P_arc( float xcentr,
            float ycentr,
            float radius,
            float angl,
            float arc,
            void (*func)(float x,float y,int ic),
            int ic) {
   extern float P_ppmm,P_sx,P_sy;
   int i,nstep;
   float dang,radangl,radarc,x,y,f;

   if (fabs(arc)>360)
      arc = 360;         // plotting of more than one full circle inhibited
   radarc = arc*Deg2Rad;

   // if diff = difference between chord and arc then, using the
   // approximation arcos(1-x) = 81.1*sqrt(x), for small x:
   f=*func==*plotm ? P_ppmm :MAX(P_sx,P_sy);
   dang = sqrt(.16*P_ppmm/MAX(f*radius,1.));
   // difference between chord and arc = .2 plit
   if (radarc<0)
      dang = -dang;
   nstep = (int)(radarc/dang);     // nr of steps is 4.97*sqrt(r) for a full circle
   if (!nstep)
      return;
   dang = radarc/nstep;

   radangl = angl*Deg2Rad;        // starting angle in radians
   for (i=0;i<=nstep;i++) {
      x = xcentr+radius*cos(radangl);
      y = ycentr+radius*sin(radangl);
      if (!i)
         func(x,y,UP);
      func(x,y,ic);
      radangl += dang;
   }
}


// $Id$
