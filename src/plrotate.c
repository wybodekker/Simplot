#include <simpltsy.h>
// __________ plrotate _____________

void plrotate(float ang) {
   extern float P_angle,P_xangle,P_yangle;

   P_angle += ang;
   P_xangle += ang;
   P_yangle += ang;
   P_set();
}


// $Id$
