#include <stdio.h>
char *P_nu2str(float num) {
   static char s[20];
   sprintf(s,"%g",num);
   return s;
}

// $Id$
