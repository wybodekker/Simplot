#include <simpltsy.h>
// __________ plpolf __________

void plpolf(float *x,float *y,int n,int kk) {
   int i,i1,i3,j,k3;
   double g0,g1,s,s0,s1,xs,ys;
   extern double P_pola[MXPOLDEG+1],P_polb[MXPOLDEG+1],P_polc[MXPOLDEG+1];
   extern int P_kpol;

   if (kk>=n)
      P_err(22,P_nu2str(kk)); // k>=n
   if (kk<0 || kk>MXPOLDEG)
      P_err(21,P_nu2str(MXPOLDEG)); // k not 0-MXPOLDEG
   P_kpol=kk;
   k3=P_kpol+1;
   for (i3=1;i3<=k3;i3++) {
      for (i=i3-1,xs=ys=s0=s1=0,j=1;j<=n;j++) {
         for (g0=0,g1=1,i1=1;i1<=i;i1++) {
            s=i1==1?0:P_polb[i1-2]*g0;
            g0=((x==NULL?j-1:x[j-1])-P_pola[i1-1])*g1-s;
            s=g0;
            g0=g1;
            g1=s;
         }
         s1+=g1*g1;
         ys+=g1*(y==NULL?j-1:y[j-1]);
         if (i!=P_kpol) {
            s0+=g0*g0;
            xs+=g1*g1*(x==NULL?j-1:x[j-1]);
         }
      }
      if (i!=P_kpol) {
         P_pola[i]=xs/s1;
         if (i!=0)
            P_polb[i-1]=s1/s0;
      }
      P_polc[i]=ys/s1;
   }
}


// $Id$
