#ifdef linux
#include <simplot.h>
void plloop()
{ extern int P_driver;
  extern Frame P_frame;
  if (P_driver!=X)
  { pldraw();
    plend();
    return;
  }
  xv_main_loop(P_frame); 
}
#endif

// $Id$
