#include <simpltsy.h>
void plevent(float x, float y, int key) {
   switch(key) {
      case 'q':
         plend();
         break;
      case MouseLeftDown:
         plhairs(x,y,TRUE,TRUE);
         plmess("%g %g",x,y);
         break;
      case MouseDrag:
         plhairs(x,y,TRUE,TRUE);
         plmess("%g %g",x,y);
         break;
      case MouseLeftUp:
         plhairs(x,y,FALSE,FALSE);
         plmess("");
         break;
   }
}

// $Id$
