#include <simpltsy.h>
#include <stdlib.h>
#include <string.h>
// __________ P_err __________
// exit with a message taken from file messages in simplot directory

void P_err(int errno,char *str) {
   char *temp=(char *)malloc(strlen(str)+16);
   sprintf(temp,"simplter %d %s ",errno,str);
   system(temp);
   free(temp);
   exit(1);
}

// $Id$
