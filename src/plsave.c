// __________ plsave _____________
#include <simpltsy.h>

void plsave() {
   extern float P_angle,P_ppmm,P_sx,P_sy,P_symhig,P_xangle,P_xoff;
   extern float P_xorig,P_xcliphi,P_xcliplo,P_yangle,P_yoff;
   extern float P_yorig,P_ycliphi,P_ycliplo,P_xpen,P_ypen;

   P_push(P_angle);
   P_push(P_sx);
   P_push(P_sy);
   P_push(P_symhig);
   P_push(P_ppmm);
   P_push(P_xangle);
   P_push(P_xoff);
   P_push(P_xorig);
   P_push(P_xpen);
   P_push(P_xcliphi);
   P_push(P_xcliplo);
   P_push(P_yangle);
   P_push(P_yoff);
   P_push(P_yorig);
   P_push(P_ypen);
   P_push(P_ycliphi);
   P_push(P_ycliplo);
}

// $Id$
