#include <simplot.h>
void plpscomt(char *comment) {
   extern int P_driver;
   extern FILE *P_file;
   if (P_driver!=PS)
      return;
   P_update();
   fprintf(P_file,"\n%%%s\n",comment);
}

// $Id$
