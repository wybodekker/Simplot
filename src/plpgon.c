#include <simpltsy.h>
// __________ plpgon __________

void plpgon(float *x,
            float *y,
            int n,
            int dash,
            int last) {
   extern int P_driver;
   extern FILE *P_file;
   static int first=1;

   plot(*x,*y,UP);
   plot(*x,*y,DOWN);
   switch(P_driver) {
#ifdef linux
      case X:
         plpline(x,y,n,"",dash);
         break;
#endif

      case PS:
         if (first)
            fprintf(P_file,"s ");
         // voorlopig gaan we ervan uit dat er maar twee contouren kunnen komen
         first=0;
         plpline(x,y,n,"",dash);
         if (last) {
            fprintf(P_file,"f ");
            first=1;
         }
         break;
   }
}

// $Id$
