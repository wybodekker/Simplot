#include <simpltsy.h>
// __________ P_winupd __________
// update extremes for plframe and bounding box
// parameters are two diagonal points of a horizontal or vertical rectangle

void P_winupd(float x,float y) {
   extern float P_xframelo,P_yframelo,P_xframehi,P_yframehi,
      P_xbboxlo, P_ybboxlo, P_xbboxhi, P_ybboxhi,
      P_xcliplo, P_ycliplo, P_xcliphi, P_ycliphi,
      P_pndia;
   float xdia,ydia;
   xdia=ydia=P_pndia/2+1;

   if (x+xdia>P_xcliphi) {
      x=P_xcliphi;
      xdia=0;
   }
   if (y+ydia>P_ycliphi) {
      y=P_ycliphi;
      ydia=0;
   }
   if (x-xdia<P_xcliplo) {
      x=P_xcliplo;
      xdia=0;
   }
   if (y-ydia<P_ycliplo) {
      y=P_ycliplo;
      ydia=0;
   }

   // update extremes for plframe
   P_xframelo=MIN(P_xframelo,x-xdia);
   P_yframelo=MIN(P_yframelo,y-ydia);
   P_xframehi=MAX(P_xframehi,x+xdia);
   P_yframehi=MAX(P_yframehi,y+ydia);

   // update bounding box
   P_xbboxlo=MIN(P_xbboxlo,x-xdia);
   P_ybboxlo=MIN(P_ybboxlo,y-ydia);
   P_xbboxhi=MAX(P_xbboxhi,x+xdia);
   P_ybboxhi=MAX(P_ybboxhi,y+ydia);
}

// $Id$
