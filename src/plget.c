#include <simplot.h>
// __________ plget __________

float plget(int name) {
   extern int P_xlog,P_ylog,P_driver,P_mode,P_text_transparant,P_key;
   extern float P_angle,P_sx,P_sy,P_symhig,P_ppmm,P_pndia;
   extern float P_xangle,P_xorig,P_xsize,P_xpen,P_yangle,P_yorig,P_ysize;
   extern float P_lineskip,P_ppmm,P_ypen,P_version;
#ifdef linux

   extern Event *P_Event;
#endif

   float dummy,value;

   // check if plinit has been called, but make an exception:
   // plget(PLOTTER) may be used to check initialization by the user

   if (P_ppmm==0)
      if (name!=PLOTTER)
         P_err(11,"");

   switch (name) {
#ifdef linux
      case EVENT_UP:
         return event_is_up(P_Event);
      case EVENT_DOWN:
         return event_is_down(P_Event);
      case EVENT_BUTTON:
         return event_is_button(P_Event);
      case EVENT_FUNCTION:
         return event_is_key_top(P_Event);
      case EVENT_ASCII:
         return event_is_ascii(P_Event);
      case EVENT_KEY:
         return P_key;
#endif

      case LINESKIP:
         return P_lineskip;
      case ANGLE:
         return P_angle-P_xangle;
      case HEIGHT:
         return P_symhig/P_ppmm;
      case OPAQUETEXT:
         return P_text_transparant/3;
      case PENDIA:
         return P_pndia/P_ppmm;
      case PLOTMODE:
         return P_mode;
      case PLOTTER:
         return P_driver;
      case RESOLUTION:
         return P_ppmm;
      case VERSION :
         return P_version;
      case XANGLE:
         return P_xangle;
      case XCROSS:
         return P_xorig;
      case XLOG:
         return (P_xlog>0) ? 1 : 0;
      case XPEN:
         P_pd(P_xpen,P_ypen,&value,&dummy);
         return value;
      case XU2M:
         return P_sx/P_ppmm;
      case XSIZE:
         return P_xsize/P_ppmm;
      case YANGLE:
         return P_yangle;
      case YCROSS:
         return P_yorig;
      case YLOG:
         return (P_ylog>0) ? 1 : 0;
      case YPEN:
         P_pd(P_xpen,P_ypen,&dummy,&value);
         return value;
      case YU2M:
         return P_sy/P_ppmm;
      case YSIZE:
         return P_ysize/P_ppmm;
      case YU2P:
         return P_sy;
      case XU2P:
         return P_sx;
      default:
         P_err(14,P_nu2str(name)); // name unknown return 0;
         return 0;
   }
}


// $Id$
