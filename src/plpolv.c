#include <simpltsy.h>
// __________ plpolv __________

float plpolv(float x) {
   extern double P_pola[MXPOLDEG+1],P_polb[MXPOLDEG+1],P_polc[MXPOLDEG+1];
   extern int P_kpol;
   int i;
   double d0=0,d1,g0=0,g1,s,s1;

   for (s1=P_polc[0],d1=0,g1=i=1;i<=P_kpol;i++) {
      s=i==1?0:P_polb[i-2]*d0;
      d0=(x-P_pola[i-1])*d1-s+g1;
      s=d0;
      d0=d1;
      d1=s;
      s=i==1?0:P_polb[i-2]*g0;
      g0=(x-P_pola[i-1])*g1-s;
      s=g0;
      g0=g1;
      g1=s;
      s1+=P_polc[i]*g1;
   }
   return s1;
}


// $Id$
