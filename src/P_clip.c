#include <simpltsy.h>
// __________ P_clip __________
// calculate clipping window in plits
// mm =-1: unclip
// mm = 1: coordinates in millimeters
// mm = 0: coordinates in user-units

void P_clip(float xmi,float ymi,float xma,float yma,int mm) {
   extern float P_xsize,P_xcliplo,P_xcliphi;
   extern float P_ysize,P_ycliplo,P_ycliphi;

   switch(mm) {
      case -1:
         P_xcliplo=P_ycliplo=0;
         P_xcliphi=P_xsize;
         P_ycliphi=P_ysize;
         break;
      case  1:
         P_mp(xmi,ymi,&P_xcliplo,&P_ycliplo);
         P_mp(xma,yma,&P_xcliphi,&P_ycliphi);
         break;
      case  0:
         P_dp(xmi,ymi,&P_xcliplo,&P_ycliplo);
         P_dp(xma,yma,&P_xcliphi,&P_ycliphi);
         break;
   }

   if (P_xcliplo>P_xcliphi)
      P_swap(&P_xcliplo,&P_xcliphi);
   // may happen when axes have been rotated.
   if (P_ycliplo>P_ycliphi)
      P_swap(&P_ycliplo,&P_ycliphi);

   P_xcliplo = MAX(P_xcliplo,0);
   P_xcliphi = MIN(P_xcliphi,P_xsize-1);
   P_ycliplo = MAX(P_ycliplo,0);
   P_ycliphi = MIN(P_ycliphi,P_ysize-1);
   P_clipbs();
   // plframe(-1,0);
}

// $Id$
