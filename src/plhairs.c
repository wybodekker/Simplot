#include <simplot.h>
void plhairs(float xp, float yp,int hor,int vert) {
   extern float	P_xcliplo;
   extern float	P_xcliphi;
   extern float	P_ycliplo;
   extern float	P_ycliphi;
   extern int P_hor_on,P_vert_on;
   extern int P_mode;
   static float xplit; // no need for extern
   static float yplit;

   P_pushi(P_mode);
   plset(PLOTMODE,GXxor);
   // clear old hairs, if any
   if (P_vert_on) {
      P_p(xplit,P_ycliplo,UP);
      P_p(xplit,P_ycliphi,DOWN);
      P_vert_on=FALSE;
   }
   if (P_hor_on) {
      P_p(P_xcliplo,yplit,UP);
      P_p(P_xcliphi,yplit,DOWN);
      P_hor_on=FALSE;
   }

   // set the new hairs, if any
   if (hor || vert) {
      P_dp(xp,yp,&xplit,&yplit);
      if (vert) {
         P_p(xplit,P_ycliplo,UP);
         P_p(xplit,P_ycliphi,DOWN);
         P_vert_on=TRUE;
      }
      if (hor) {
         P_p(P_xcliplo,yplit,UP);
         P_p(P_xcliphi,yplit,DOWN);
         P_hor_on=TRUE;
      }
   }
   P_p(xplit,yplit,UP);
   plset(PLOTMODE,(int)P_popi());
}

// $Id$
