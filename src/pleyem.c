#include <simpltsy.h>
// __________ pleyem __________

void pleyem(float xey,
            float yey,
            float zey,
            float xfoc,
            float yfoc,
            float zfoc) {
   extern int P_eyeset;
   extern float P_d2,P_d3,P_d3d3,P_xdis,P_xeye,P_xfocus,P_ydis,P_yeye,P_yfocus,P_zdis,P_zeye,P_zfocus;

   P_eyeset = TRUE;
   P_xeye = xey;
   P_yeye = yey;
   P_zeye = zey;
   P_xfocus = xfoc;
   P_yfocus = yfoc;
   P_zfocus = zfoc;
   P_xdis = P_xeye-P_xfocus;
   P_ydis = P_yeye-P_yfocus;
   P_zdis = P_zeye-P_zfocus;
   P_d2 = hypot(P_xeye-P_xfocus,P_yeye-P_yfocus);
   P_d3 = hypot(P_d2,P_zeye-P_zfocus);
   P_d3d3 = P_d3*P_d3;
   if (P_d2<1.e-30)
      P_err(9,""); // eye too close to focus
}


// $Id$
