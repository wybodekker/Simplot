#include <simpltsy.h>
// __________ plarcr __________

void plarcr(float dx,
            float dy,
            float a,
            int ic
           ) {
   P_arc(plget(XPEN)+dx,
         plget(YPEN)+dy,
         hypot(dx,dy),atan2(dy,dx)/Deg2Rad+180.,a,plot,ic);
}

// $Id$
