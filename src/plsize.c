#include <simplot.h>
#include <string.h>
// __________ plsize __________
// return stringwidth in mm

float plsize(char *s) {
   float width=0;
   extern float *P_curwidths,*P_widths0,*P_widths1;
   extern int P_driver;
   extern float P_ppmm;
#ifdef linux

   extern XFontStruct     *P_font_info;
#endif

   float *widths_ptr;
   float factor=1;
   int offset=0;

   if (P_ppmm==0)
      P_err(11,"");
   P_update();
   switch(P_driver) {
      case PS:
         widths_ptr=P_curwidths; // points tot the current widths-table
         while (*s) {
            if (strchr("^_@#",*s)) {
               if (*s==*(s+1)) {
                  s++;
               } else {
                  switch(*s) {
                     case '@':
                        widths_ptr=(P_widths0-widths_ptr)+P_widths1; // switch to other table
                        break;
                     case '_':
                     case '^':
                        factor=1.66667-factor;           // toggle between 1 and 0.66667
                        break;
                     case '#':
                        offset=128-offset;
                        break;
                  }
                  s++;
                  continue;
               }
            }
            width+=(factor*(*(widths_ptr+*(s)+offset)));
            s++;
         }
         break;
      case X:
#ifdef linux

         width=XTextWidth(P_font_info,s,strlen(s))/P_ppmm;
#endif

         break;
   }
   return width;
}

// $Id$
