#include <simpltsy.h>

void plsort(float *x,float *y,int n) {
   register int a,b;
   float tx,ty;

   for (a=1;a<abs(n);a++) {
      tx = x[a];
      ty = y[a];
      b = a-1;
      while (b>=0 && ((tx<x[b])==(n>0))) {
         x[b+1] = x[b];
         y[b+1] = y[b];
         b--;
      }
      x[b+1] = tx;
      y[b+1] = ty;
   }
}


// $Id$
