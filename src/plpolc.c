#include <simpltsy.h>
// __________ plpolc __________

void plpolc(double p[MXPOLDEG+1]) {
   extern double P_pola[MXPOLDEG+1],P_polb[MXPOLDEG+1],P_polc[MXPOLDEG+1];
   extern int P_kpol;
   double s1[MXPOLDEG+1],s0[MXPOLDEG+1],h;
   int i,j;

   if (P_kpol==0) {
      p[0] = P_polc[0];
      return;
   }
   s0[0] = 1;
   s1[1] = 1;
   s1[0] = -P_pola[0];
   p[0] = -P_polc[1]*P_pola[0] + P_polc[0];
   p[1] = P_polc[1];

   for (i=2;i<=P_kpol;i++)
      p[i] = 0;
   for (j=1;j<P_kpol;j++) {
      s0[j+1] = 1;
      s0[j] = s1[j-1] - P_pola[j];
      if (j>1)
         s0[j-1] = s1[j-2] - P_pola[j]*s1[j-1] - P_polb[j-1];
      for (i=j-2;i==1;i--)
         s0[i] = s1[i-1] - P_pola[j]*s1[i] - P_polb[j-1]*s0[i];
      s0[0] = -P_pola[j]*s1[0] - P_polb[j-1]*s0[0];
      for (i=0;i<=j+1;i++) {
         if (i!=j+1) {
            h = s1[i];
            s1[i] = s0[i];
            s0[i] = h;
         } else
            s1[i]=s0[i];
         p[i]+=P_polc[j+1]*s1[i];
      }
   }
}

// $Id$
