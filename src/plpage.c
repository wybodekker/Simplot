#include <simplot.h>
// __________ plpage __________

void plpage() {
   extern int P_driver,P_pagnum;
   extern int P_dxup,P_dyup,P_xbas0,P_ybas0;
   extern float P_xcliplo,P_xcliphi,P_xsize,P_ycliplo,P_ycliphi,P_ysize,P_ybase;
   extern float P_xoff,P_yoff,P_xorg,P_yorg,P_sx,P_sy,P_ppmm,P_xpen,P_ypen;
   extern float P_xorig,P_yorig,P_xbase,P_ybase;
   extern FILE *P_file;
#ifdef linux

   extern Display *P_display;
   extern XID     P_win;
#endif

   P_sx=P_sy=	P_ppmm;
   P_xoff=P_dxup=P_xcliplo=P_xpen=P_xbas0=P_xorig=P_xbase=0;
   P_yoff=P_dyup=P_ycliplo=P_ypen=P_ybas0=P_yorig=P_ybase=0;
   P_xcliphi=	P_xsize;
   P_ycliphi=	P_ysize;
   plmvorgm(P_xorg,P_yorg);
   plframe(-1,0);      // initializes plframe
   plset(PENDIA,.1); 		// initial linewidth
   plset(PLOTMODE,GXcopy);
   plset(CAPSTYLE,CapRound);
   plset(JOINSTYLE,JoinRound);
   plset(HEIGHT,SYMHIG);
   P_set();            // initializes P_angle and height constants.
   P_ybase = -1;       // initialize plreserv

   switch(P_driver) {
      case PS:
         if (P_pagnum++)
            fprintf(P_file,"s h\n");
         // attempt to insert page markers, but it does not work:
         // see also simpltps.cc, which should insert the first %%Page: 1 1
         fprintf(P_file,"%%%%Page: %d %d\nbp\n",P_pagnum,P_pagnum);
         break;
#ifdef linux

      case X:
         plhairs(0,0,FALSE,FALSE);
         plmess("");
         XClearWindow(P_display,P_win);
#endif

   }
   P_update();
}

// $Id$
