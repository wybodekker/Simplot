// __________ plformat __________
// plot text using PS fonts
// pen position unchanged

#include <simplot.h>
#include <string.h>
float plformat(float rl,float ud,char *format,...) {
   extern float P_angle,P_symsin,P_symcos,P_symhig,P_ppmm,P_xpen,P_ypen;
   extern float P_ppmm,P_lineskip;
   extern FILE *P_file;
   extern float P_Xsize0; // data for font0
   extern float P_Xsize1; // data for font1
   extern int P_text_transparant,P_driver,P_curfont;
   extern float P_ysize;
   extern XID     P_win;
   extern Display *P_display;
   extern GC      P_gc;

   float h,corr,wc,ws,hc,hs,dx,dy,dxrot,dyrot;
   char *p,*q,*s,temp[1024];
   int offset=0;
   char *newln;
   static char fnt[17]="cb uf\0cb lf\0cb w";
#define NORMAL (fnt+12+P_text_transparant)
#define SUPER  (fnt+P_text_transparant)
#define SUB    (fnt+6+P_text_transparant)

   char *show=NORMAL; // initially normal (no sub or superscript)
   int oldfont=P_curfont;
   float width;
   va_list ap;
   va_start(ap,format);
   if (!*format || fabs(P_symhig)<1e-5)
      return 0;

   if (vsnprintf(temp,1023,format,ap)>1023) {
      P_err(49,"");
      // this problem should be solved via malloc, of course, but my trials failed...
   }
   va_end(ap);
   // find out how many newlines are in the string
   // but first replace any "\n" sequences with real newlines
   // (these sequences may occur instead of real newlines after user-input
   // of strings, like in the simplot program)

   while ((int)(newln=strstr(temp,"\\n"))) {
      strcpy(newln,newln+1);
      *newln='\n';
   }
   s=temp-1;

   // find the text height in units of character height:
   h=1;
   while((int)(s=strchr(s+1,'\n')))
      h+=P_lineskip;

   s=temp;

   if (P_driver==X) {
      // for now, we just skip ^,@,#,_
      q=p=s;
      while (*q) {
         switch (*q) {
            case '^':
            case '_':
            case '#':
            case '@':
               q++;
               break;
            default:
               *(p++)=*(q++);
         }
      }
      *p='\0';
   }
   dy=((ud+.5)*h-1)*P_symhig;          // text yshift in plits
nextline:
   newln=strchr(s,'\n');
   if (newln)
      *newln=0;
   // update limits for the other text corners:
   width=plsize(s)*P_ppmm; // text width in plits
   dx=(rl-.5)*width;           // text xshift in plits
   dxrot=dx*P_symcos-dy*P_symsin;
   dyrot=dx*P_symsin+dy*P_symcos;

   // correction for X, determined by experience.
   // without the correction, characters are plotted about 1 plit of where
   // we want them, either because of rounding errors or because X does put
   // space after, but not before the symbols need to find that out precisely

   corr=P_driver==X?1.5:0;

   P_plotr(dxrot+corr,dyrot,UP);

   // update the bounding box by plotting pen-up around the text
   // we go 0.35 nominal textheights above and below the text to
   // accomodate for eventual sub- and super-scripts
   ws=width*P_symsin;
   wc=width*P_symcos;
   hs=P_symhig*P_symsin;
   hc=P_symhig*P_symcos;
   P_plotr(0,-hc*.35,UP);  // go lower left
   P_plotr( wc-corr, ws,UP); // to lower right
   P_plotr(-hs, hc*1.7,UP); // to upper right
   P_plotr(-wc,-ws,UP); // to upper left
   P_plotr( hs+corr,-hc*1.35,UP); // back to lower left
   P_update();

   switch(P_driver) {
      case PS:
         fprintf(P_file,"s g ");
         if (P_angle!=0)
            fprintf(P_file,"%g rotate ",P_angle);
         fprintf(P_file,"(");
         while(*s) {
            if (strchr("^_@#",*s)) 	// if this is a special character
               { if (*s==*(s+1))		// if next char is the same
                  { if (offset)
                     fprintf(P_file,"\\%o",(int)(*s)+offset); // just output
                  else
                     fputc((int)(*s),P_file);
                  s+=2; 			// and skip both
               } else {
                  switch(*(s++)) {
                     case '@': // toggle between fonts
                        P_curfont=1-P_curfont;
                        fprintf(P_file,") %s %s %g dup /symsize exch def newfont\n(",
                                show,
                                P_curfont?"font1":"font0",
                                P_symhig/(P_curfont?P_Xsize1:P_Xsize0));
                        break;
                     case '#': // toggle between lower and upper part of ASCII table
                        offset=128-offset;
                        break;
                     case '^': // toggle normal/superscript
                        fprintf(P_file,") %s (",show);
                        show = show==SUPER ? NORMAL : SUPER;
                        break;
                     case '_': // toggle normal/subscript
                        fprintf(P_file,") %s (",show);
                        show = show==SUB ? NORMAL : SUB;
                        break;
                  }
               }
            } else {
               if (offset && *s != 32) // offset space recently changed into euro symbol-((
                  fprintf(P_file,"\\%o",(int)(*(s++))+offset);
               else {
                  if (*s=='(' || *s==')' || *s=='\\')
                     fputc('\\',P_file);
                  fputc((int)(*(s++)),P_file);
               }
            }
         }
         fprintf(P_file,") %s r ",show);
         show=NORMAL;	// next call must restart with normal
         break;
      case X:
         if (P_text_transparant) 
            XDrawString(P_display,P_win,P_gc,(int)P_xpen,(int)(P_ysize-P_ypen),s,strlen(s));
         else
            XDrawImageString(P_display,P_win,P_gc,(int)P_xpen,(int)(P_ysize-P_ypen),s,strlen(s));
         break;
   }
   P_plotr(-dxrot-corr,-dyrot,UP); // return to starting point
   if (newln) {
      s=++newln;
      dy-=P_lineskip*P_symhig;
      goto nextline;
   }
   P_curfont=oldfont;
   return width/P_ppmm;
}

// $Id$
