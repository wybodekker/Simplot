#include <simpltsy.h>
// __________ plpoly __________

void plpoly(float *x,
            float *y,
            int n,
            int kk,
            float xmin,
            float xmax,
            int ic) {
   extern float P_xcliplo,P_ycliplo,P_ycliphi;
   float dummy,ymin,ymax,plpolv(float);
   plpolf(x,y,n,kk);
   P_pd(P_xcliplo,P_ycliplo,&dummy,&ymin);
   P_pd(P_xcliplo,P_ycliphi,&dummy,&ymax);
   plfunc(plpolv,xmin,ymin,xmax,ymax,ic);
}


// $Id$
