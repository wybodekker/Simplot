#ifdef linux
#include <simplot.h>
void plbutton(char *label,void (*func)(void)) {
   extern Panel P_panel;
   extern int P_driver;
   if (P_driver==X)
      xv_create(P_panel,PANEL_BUTTON,
                PANEL_LABEL_STRING,	label,
                PANEL_NOTIFY_PROC,	func,
                NULL);
}
#else
void plbutton(void) {}
#endif

// $Id$
