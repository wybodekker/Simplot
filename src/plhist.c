#include <simpltsy.h>
// __________ plhist __________

void plhist(float *x,float *y,int n,int type, int baseline,float ybase) 
{
  plhiss(x,y,n,type,baseline,ybase,DOWN,0,0,DOWN);
}
 

// $Id$
