// plot of f(x)=x*x-cos(18x)-1
// This is a cross-section at y=0 in the plot of pltrace3.c

#include <simplot.h>
#include <math.h>

float func(float x) {
   return x*x-cos(x*18)-1;
}
int main() {
   plinit(PS,"plfunc1",A4,105,80,"","");
   plset(CROSS,TRUE);
   plaxes(-1,-2,1,2,150,100,"x","f(x)","Cross-section at y=0 in pltrace3.c:\nf(x)=X^2^-cos(18x)-1");
   plrect(-1,-2,1,2);
   plfunc(func,-1,-2,1,2,DOWN);
   exit(0);
}
// $Id$
