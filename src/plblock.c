#include <simplot.h>
// __________ plblck __________

void plblock(float x1,
             float y1,
             float z1,
             float x2,
             float y2,
             float z2) {
   float dx,dy,dz;
   int i;

   static int ix[] = {1, 0,-1, 0, 0, 1, 0, 0, 0, 0, 0,-1, 0, 0, 0, 0 };
   static int iy[] = {0, 1, 0,-1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0,-1, 0 };
   static int iz[] = {0, 0, 0, 0, 1, 0,-1, 1, 0,-1, 1, 0,-1, 1, 0,-1 };

   dx = x2-x1;
   dy = y2-y1;
   dz = z2-z1;
   plot3(x1,y1,z1,UP);
   for (i=0;i<16;i++)
      plotr3(dx*ix[i],dy*iy[i],dz*iz[i],DOWN);
}


// $Id$
