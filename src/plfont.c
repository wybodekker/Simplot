#include <simplot.h>
// __________ plfont __________
// toggle between fonts

void plfont(void) {
   extern FILE *P_file;
   extern float P_symhig;
   extern float *P_widths0; // data for font 0
   extern float *P_widths1; // data for font 1
   extern float *P_curwidths;
   extern int P_driver,P_curfont;
   extern char *P_font0,*P_font1;
   extern float P_Xsize0,P_Xsize1;
#ifdef linux

   extern XFontStruct     *P_font_info;
   extern Display         *P_display;
#endif

   P_curfont=1-P_curfont;
   P_curwidths=P_curfont?P_widths1:P_widths0;
   switch(P_driver) {
      case PS:
         fprintf(P_file,"%s %g dup /symsize exch def newfont\n",
                 P_curfont?"font1":"font0",
                 P_symhig/(P_curfont?P_Xsize1:P_Xsize0));
         break;
#ifdef linux

      case X:
         if (!(P_font_info = XLoadQueryFont(P_display,
                                            P_curfont?P_font1:P_font0)))
            P_err(42,P_curfont?P_font1:P_font0);
         break;
#endif

   }
}

// $Id$
