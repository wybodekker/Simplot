// __________ plarrowm __________

#include <simpltsy.h>
void plarrowm(float dx,
              float dy,
              float dptr,
              float angs,
              float angl,
              int dubbel,
              int open,
              int filled,
              int perp,
              char *text) { 
  plarrow(dx/plget(XU2M),dy/plget(YU2M),dptr,angs,angl,dubbel,open,filled,perp,text);
}

// $Id: 
