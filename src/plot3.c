#include <simpltsy.h>
// __________ plot3 ___________

void plot3(float x,float y,float z,int ic) {
   float xm,ym,zm;
   P_dm(x,y,z,&xm,&ym,&zm);
   plotm3(xm,ym,zm,ic);
}


// $Id$
