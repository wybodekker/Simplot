#include <simpltsy.h>
// __________ P_dm ___________
// convert 3d-user coordinates to mm

void P_dm(float xd,float yd,float zd,float *xm,float *ym,float *zm) {
   extern float P_xorg,P_xscale,P_yorg,P_yscale,P_zorg,P_zscale;

   *xm = (xd-P_xorg)*P_xscale;
   *ym = (yd-P_yorg)*P_yscale;
   *zm = (zd-P_zorg)*P_zscale;
}


// $Id$
