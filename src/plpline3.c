#include <simplot.h>
// __________ plpline __________

void plpline3(float *x,float *y,float *z,int n,char *marker,int dash) {
   extern int P_text_transparant;
   int i;

   P_pushi(P_text_transparant);
   P_text_transparant=0;
   plot3(*x,*y,*z,UP);
   for (i=0;i<n;i++)
      plot3(x[i],y[i],z[i],dash);

   // plot labels separately, thus overprinting the line
   if (*marker)
      for (i=0;i<n;i++) {
         plot3(x[i],y[i],z[i],UP);
         plformat(0,0,marker);
      }
   P_text_transparant=P_popi();
}

// $Id$
