#include <simpltsy.h>
// __________ plrectrm ____________

void plrectrm(float dx,float dy) {
   extern float P_xpen,P_ypen,P_ppmm;

   P_rect(P_xpen,   P_ypen,
          P_xpen+dx*P_ppmm,P_ypen+dy*P_ppmm,
          0
         );
}


// $Id$
