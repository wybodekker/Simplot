#include <simpltsy.h>
// __________ pleye ___________

void pleye( float P_xeye,
            float P_yeye,
            float P_zeye,
            float xfoc,
            float yfoc,
            float zfoc) {
   float xe,ye,ze,xf,yf,zf;

   P_dm(P_xeye,P_yeye,P_zeye,&xe,&ye,&ze);
   P_dm(xfoc,yfoc,zfoc,&xf,&yf,&zf);
   pleyem(xe,ye,ze,xf,yf,zf);
}


// $Id$
