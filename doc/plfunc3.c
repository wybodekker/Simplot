// __________ plfunc3 test__________ 
#include <math.h>
#include <simplot.h>
float fsin(float xx,float yy)
{ float x,y;
  x = 15*sin(xx*M_PI/180); if (fabs(x) < .1) x = .1;
  y = 30*sin(yy*M_PI/180); if (fabs(y) < .1) y = .1;
  return (sin(x)/x+.25)*sin(y)/y*50;
}
 
int main()
{ plinit(PS,"plfunc3",A4,100,100,"","");
  plfunc3(fsin,-50, -50, -50,
                50,  50,  50,
               100,-100, 100,1,1);
  plot(0,-50,UP);
  plformat(0,0,"(sin(x)/x+.25)*sin(y)/y*50");
  plframe(5,3);
  plend();
  exit(0);
}

// $Id$
