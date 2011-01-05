// pltrace2 - traces contours of the function:

//      sin(15*sin(x))          sin(30*sin(y))
//     (-------------- + .25) * -------------- * 150
//          15*sin(x)               30*sin(y)

#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <simplot.h>
#define XMIN -50
#define YMIN -50
#define XMAX +50
#define YMAX +50
#define XL   150
#define YL   150
#define RESOL .3
#define GRID   2
float z;

float efsin(float xx,float yy) {
   float x,y;
   x = 15*sin(xx*M_PI/180);
   if (fabs(x)<.1)
      x = .1;
   y = 30*sin(yy*M_PI/180);
   if (fabs(y)<.1)
      y = .1;
   return (sin(x)/x+.25)*sin(y)/y*150-z;
}

int main() {
   char ident[2]=" ";
   extern float efsin(float,float);
   int i;

   plinit(PS,"pltrace2",A4,30,30,"","");
   plaxes(XMIN,YMIN,XMAX,YMAX,XL,YL,"x","y",
          "Z=[sin(15sinX)/(15sinX)+.25] sin(30sinY)/(30sinY)*150");
   plrect(XMIN,YMIN,XMAX,YMAX);
   plset(OPAQUETEXT,TRUE);
   for (i=0,z=1;i<=8;i++) {
      ident[0]=i+'1';
      pltrace(ident,efsin,XMIN,YMIN,XMAX,YMAX,RESOL,GRID,DOWN);
      z *= 2;
   }
   plframe(5,3);
   plend();
   exit(0);
}
// $Id$
