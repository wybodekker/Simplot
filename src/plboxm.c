#include <simpltsy.h>
//  __________ plboxm __________

void plboxm(float xmin,float ymin, float xmax,float ymax,float r) {
   float dx=xmax-xmin-r*2, dy=ymax-ymin-r*2;
   plotm(xmax-r,ymax,UP);
   plotrm(-dx,  0,DOWN);
   plarcrm(0,-r,90,DOWN);
   plotrm(  0,-dy,DOWN);
   plarcrm( r,0,90,DOWN);
   plotrm( dx,  0,DOWN);
   plarcrm(0, r,90,DOWN);
   plotrm(  0, dy,DOWN);
   plarcrm(-r,0,90,DOWN);
}

// $Id$
