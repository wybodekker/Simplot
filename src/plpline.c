#include <simplot.h>
// __________ plpline __________

void plpline(float *x,float *y,int n,char *marker,int dash) {
   extern int P_text_transparant;
   int i;

   P_pushi(P_text_transparant);
   P_text_transparant=0;
   plot(*x,*y,UP);
   for (i=0;i<n;i++)
      plot(x[i],y[i],dash);

   // plot labels separately, thus overprinting the line
   if (*marker)
      for (i=0;i<n;i++) {
         plu(x[i],y[i]);
         plformat(0,0,marker);
      }
   P_text_transparant=P_popi();
}

// $Id$
