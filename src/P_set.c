#include <simpltsy.h>
// __________ P_set __________
// calculates angle constants (which change when angles change.)
// P_set must be called whenever axis angle, symbol angle or symbol
// height is changed

void P_set() {
   extern float P_xsin,P_xangle,P_xcos;
   extern float P_ysin,P_yangle,P_ycos,P_symsin,P_angle,P_symcos;

   P_xsin = sin(P_xangle*Deg2Rad);
   P_xcos = cos(P_xangle*Deg2Rad);
   P_ysin = sin(P_yangle*Deg2Rad);
   P_ycos = cos(P_yangle*Deg2Rad);

   P_symsin = sin(P_angle*Deg2Rad);
   P_symcos = cos(P_angle*Deg2Rad);
}


// $Id$
