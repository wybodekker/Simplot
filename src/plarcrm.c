#include <simpltsy.h>
// __________ plarcrm __________

void plarcrm(float dx,
             float dy,
             float a,
             int ic
            ) {
   extern float P_xpen,P_ypen,P_xoff,P_yoff,P_ppmm;
   if (P_ppmm==0)
      P_err(11,"");
   P_arc((P_xpen-P_xoff)/P_ppmm+dx,
         (P_ypen-P_yoff)/P_ppmm+dy,
         hypot(dx,dy),atan2(dy,dx)/Deg2Rad+180.,a,plotm,ic);
}

// $Id$
