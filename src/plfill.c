// __________ plfill __________
#include <simpltsy.h>
void plfill(void) {
   extern FILE *P_file;
   extern int P_driver;
   extern float P_red,P_green,P_blue,P_red_fill,P_green_fill,P_blue_fill;
   switch (P_driver) {
      case PS:
         fprintf(P_file,"g %g %g %g setrgbcolor f r %g %g %g setrgbcolor s ",
                 P_red_fill,P_green_fill,P_blue_fill,P_red,P_green,P_blue);
   }
}

// $Id$
