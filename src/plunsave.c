// __________ plunsave _____________
#include <simpltsy.h>

void plunsave() {
   extern float P_angle,P_sx,P_sy,P_symhig,P_ppmm,P_xangle,P_xoff;
   extern float P_xorig,P_xcliphi,P_xcliplo,P_yangle,P_yoff;
   extern float P_yorig,P_ycliphi,P_ycliplo,P_xpen,P_ypen;

   P_ycliplo	=P_pop();
   P_ycliphi	=P_pop();
   P_ypen	=P_pop();
   P_yorig	=P_pop();
   P_yoff	=P_pop();
   P_yangle	=P_pop();
   P_xcliplo	=P_pop();
   P_xcliphi	=P_pop();
   P_xpen	=P_pop();
   P_xorig	=P_pop();
   P_xoff	=P_pop();
   P_xangle	=P_pop();
   P_ppmm	=P_pop();
   P_symhig	=P_pop();
   P_sy		=P_pop();
   P_sx		=P_pop();
   P_angle	=P_pop();
   P_set();
   P_clipbs();
}

// $Id$
