#include <simpltsy.h>

void pldot(float x,float y,float dia) {
   extern int P_point;
   extern float P_ppmm,P_pndia;
   float olddia=P_pndia;

   P_pndia=dia*P_ppmm;
   P_point=TRUE;
   plot(x,y,UP);
   plot(x,y,DOWN);
   P_point=FALSE;
   P_pndia=olddia;
}

// $Id$
