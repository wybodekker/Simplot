#include <simplot.h>
#include <string.h>
// __________ plmess __________
void plmess(char *format,...) {
   static char message[1024]=""; // hold the last messages displayed
   extern float P_xmessage,P_ymessage,P_red,P_green,P_blue;
   extern int P_mode,P_driver,P_print;
#ifdef linux

   static float red=0,green=0,blue=0;  // color of that last message
   char *c;
   extern Display *P_display;
#endif

   va_list ap;

   if (P_driver!=X) {
      va_start(ap,format);
      vsprintf(message,format,ap);
      va_end(ap);
      fprintf(stderr,message);
   } else {
#ifdef linux
      plsave();
      plunclip();

      // Clear last message by rewriting it
      P_p(P_xmessage,P_ymessage,UP);
      P_pushi(P_mode);
      plset(PLOTMODE,GXxor);
      P_push(P_red); 			// save current color
      P_push(P_green);
      P_push(P_blue);
      plcolor(red,green,blue);		// set to old message's color
      plformat(0,-.5,message);      	// erase old message
      blue=P_pop();			// restore current color
      green=P_pop();
      red=P_pop();
      plcolor(red,green,blue);

      // print the new message
      va_start(ap,format);
      vsprintf(message,format,ap);	// get new message
      va_end(ap);
      if ((c=strchr(message,7)))   	// if message contains a bell
      { strcpy(c,c+1);			// remove it
         fprintf(stderr,"");		// and ring the bell
         fflush(stderr);			// bell should not stay in the buffer
      }
      plformat(0,-.5,message);
      if (P_print)
         printf(message);
      plset(PLOTMODE,(int)P_popi());
      XFlush(P_display);
      plunsave();
#endif

   }
}

// $Id$
