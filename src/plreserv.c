#include <simpltsy.h>
// __________ plreserv __________

void plreserv(float xrg,float yrg,float yhigh) {
   extern float P_ppmm,P_xbase,P_xbboxhi,P_xcliplo,P_ybase,P_ycliplo,P_ycliphi;
   extern float P_xoff,P_yoff;
   P_ybase -= yhigh*P_ppmm;
   if (P_ybase<=P_ycliplo)    // figure does not fit below previous figure.
   { P_xbase = MAX(P_xbboxhi,P_xcliplo);
      P_ybase = P_ycliphi-yhigh*P_ppmm;
   }
   P_xoff=P_xbase+xrg*P_ppmm;
   P_yoff=P_ybase+yrg*P_ppmm;
   P_p(P_xoff,P_yoff,UP);
}

// $Id$
