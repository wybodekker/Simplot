#include <simpltsy.h>
// __________ plexit __________

void plexit(char *s) {
   plend();
   fprintf(stderr,"%s\n",s);
   exit(1);
}

// $Id$
