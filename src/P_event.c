#ifdef linux
#include <simplot.h>

// serves just to make Xview syntax invisible for the user
void win_set_kbd_focus(int,int); // removes a warning, don't know why
void P_event(Xv_Window window, Event *event) {
   extern Event *P_Event;
   extern float P_ysize;
   extern int P_key;
   float xevent,yevent;

   // ==== not here: prevents user using right mouse button !
   // extern Menu P_menu;
   // if (event_action(event)==ACTION_MENU && event_is_down(event))
   // { menu_show(P_menu,window,event,NULL);
   //   return;
   // }

   if (event_id(event)==LOC_WINENTER || event_id(event)==WIN_REPAINT ) {
      win_set_kbd_focus(window,xv_get(window,XV_XID));
      return;
   }
   P_Event=event; // save the event pointer for plget
   P_key=(event_is_up(event)?-1:1)*event_action(event); // save for plget
   P_pd(event_x(event),P_ysize-event_y(event),&xevent,&yevent);
   plevent(xevent,yevent,P_key);
}
#endif

// $Id$
