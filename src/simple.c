#include <simplot.h>

void plevent(float x, float y, int key) {
   static float xx,yy;
   static int leftdown=FALSE;
   switch(key) {
      case 'q':
         plend();
         exit(0);
         break;
      case MouseMiddleDown:
         plmess("%g %g",x,y);
         plhairs(x,y,TRUE,TRUE);
         break;
      case MouseLeftDown:
         leftdown=TRUE;
         plmess("%g %g",x,y);
         plu(xx=x,yy=y);
         break;
      case MouseDrag:
         plmess("%g %g",x,y);
         if (leftdown) {
            plu(xx,yy);
            pld(xx=x,yy=y);
         } else {
            plhairs(x,y,TRUE,TRUE);
         }
         break;
      case MouseLeftUp:
      case MouseMiddleUp:
         leftdown=FALSE;
         plhairs(x,y,FALSE,FALSE);
         plmess("");
         break;
   }
}

int main(void) {
   plinit(X,"",200,200,15,15,"","");
   plloop();
   exit(0);
}

// $Id$
