#include <simpltsy.h>
// __________ plscale3 __________

void plscale3(float xmin,
              float ymin,
              float zmin,
              float xmax,
              float ymax,
              float zmax,
              float xl,
              float yl,
              float zl) {
   extern float P_xorg,P_yorg,P_zorg,P_xscale,P_yscale,P_zscale;

   P_xorg = xmin;
   P_yorg = ymin;
   P_zorg = zmin;
   P_xscale = xl/(xmax-xmin);
   P_yscale = yl/(ymax-ymin);
   P_zscale = zl/(zmax-zmin);
}


// $Id$
