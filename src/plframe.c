#include <simpltsy.h>
// __________ plframe __________

void plframe(float dist,float radius) {
   extern float P_xpen,P_ypen,P_xframelo,P_xframehi,P_yframelo,P_yframehi;
   extern float P_ppmm,P_xoff,P_yoff;
   float xold,yold;

   if (P_ppmm==0)
      P_err(11,"");
   if (dist>=0) {
      if (P_xframelo>P_xframehi)
         return;
      xold = P_xpen;
      yold = P_ypen;       // remember original position
      plboxm((P_xframelo-P_xoff)/P_ppmm-dist,
             (P_yframelo-P_yoff)/P_ppmm-dist,
             (P_xframehi-P_xoff)/P_ppmm+dist,
             (P_yframehi-P_yoff)/P_ppmm+dist,radius);
      P_p(xold,yold,UP);                     // return to original position
   } else {
      P_xframelo = MAXFLOAT;
      P_xframehi = -MAXFLOAT;
      P_yframelo = MAXFLOAT;
      P_yframehi = -MAXFLOAT;
   }
}

// $Id$
