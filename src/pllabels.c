#include <simplot.h>
// __________ pllabels __________

void pllabels(
   float *x,float *y, 	// positions of the labels
   char **label,		// pointers to the labels
   int n,		// number of labels
   float dx,float dy,	// offsets for plformat
   float angle,		// text angle
   int transparant	// true for transparant, false for opaque drawing
) {
   extern int P_text_transparant;
   extern float P_angle;
   int i;

   P_pushi(P_text_transparant);
   P_push(P_angle);
   P_angle=angle;
   P_set();
   P_text_transparant=transparant;

   for (i=0;i<n;i++) {
      plu(x[i],y[i]);
      if (label[i])
         plformat(dx,dy,label[i]);
   }
   P_angle=P_pop();
   P_set();
   P_text_transparant=P_popi();
}

// $Id$
