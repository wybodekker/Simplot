/* __________ plsmooth __________
  plotting a noise modulated sine with and without smoothing
  features: use of plaxfit, plpline, plformat
            smoothing
*/
#include <stdlib.h>
#include <math.h>
#include <simplot.h>
#define NPOINTS 200
#define RANGE 23
int main()
{ float x[NPOINTS],y[NPOINTS];
  int i;
  plinit(PS,"plsmooth",A4,50,50,"","");

  for (i=0;i<NPOINTS;i++)     // loop generates the noise-modulated sine data 
  { x[i]=i/10.;
    y[i]=sin(x[i])+(float)rand()/RAND_MAX-.5;
  }
  plaxfit(x,y,NPOINTS,10,130,80,"@a@ (radians)","sin @a@"," ");
                                  // fits axes to the data 
  plotm(0,0,UP);
  plformat(.5,-.5,"\n%d-point smooth of noisy sine",RANGE);
                                  // report smoothing range 
  plset(HEIGHT,1);                // make symbols small giving dots 
  plpline(x,y,NPOINTS,"O",UP);    /* plot unsmoothed data.
                                     mark with O's, no connecting line */
  if (plget(PLOTTER)!=PS) plcolor(Red);
  plsmooth(y,NPOINTS,RANGE);      // smooth the data 
  plpline(x,y,NPOINTS,"",DOWN);   // and plot again. no marking symbols 
  plframe(5,3);
  plend();
  exit(0);
}

// $Id$
