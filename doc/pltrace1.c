#include <stdlib.h>
#include <math.h>
#include <simplot.h>
#define RESOL .5
#define GRID 1
#define FIRST -2
#define LAST 2
#define STEP .5
float z;

// pltrace1 - traces contours of the function:
// f(x,y)=x^2+y^2-cos(18x)-cos(18y)

float func(float x,float y) {
   float r = x*x+y*y-cos(18*x)-cos(18*y)-z;
   return r;
}

int main() {
   extern float func(float,float);

   plinit(PS,"pltrace1",A4,30,30,"","");
   plaxes(-1,-1,1,1,150,150,"x","y",
          "f(x,y)=x^2^+y^2^-cos(18x)-cos(18y)");
   plrect(-1,-1,1,1);
   for (z=FIRST;z<=LAST;z+=STEP) {
      if (z<-0.1)
         plcolor(Red);
      else
         if (z>0.1)
            plcolor(Blue);
         else
            plcolor(Black);
      pltrace(func,-1,-1,1,1,RESOL,GRID,"",DOWN);
   }
   plframe(5,3);
   exit(0);
}

// $Id$
