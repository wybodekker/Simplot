#include <simpltsy.h>
// __________ plotm3 __________

void plotm3(float x,float y,float z,int ic) {
   extern float P_d2,P_d3,P_d3d3,P_xdis,P_xfocus,P_xpen3,P_ydis,
      P_yfocus,P_ypen3,P_zdis,P_zfocus,P_zpen3,P_ppmm;
   extern int P_eyeset;
   float p,p1;

   if (P_ppmm==0)
      P_err(11,"");
   if (!P_eyeset)
      P_err(20,""); // eye-position not set
   P_xpen3 = x;
   P_ypen3 = y;
   P_zpen3 = z;
   p = (P_xdis*(P_xpen3-P_xfocus)+P_ydis*(P_ypen3-P_yfocus)+P_zdis*(P_zpen3-P_zfocus))/P_d3d3;
   p1 = (1-p)*P_d2;
   plot(-(P_ydis*(P_xpen3-P_xfocus)-P_xdis*(P_ypen3-P_yfocus))/p1,
        P_d3*((P_zpen3-P_zfocus)-P_zdis*p)/p1,
        ic);
}


// $Id$
