#include <simpltsy.h>
#include <string.h>
#include <simpltfn.h>
// __________ P_font __________
// choose new font

int P_font(char *fontname, float *widths, float *Xsize) {
   FILE *fontw=0;
   char *temp,*p;
   extern float P_symhig;
   int i,j,iso;

   // open file containing character widths of 1 plit font
   // if the env var SIMPLOTFONTDIR is defined (during compilation) use it:
   p = getenv("SIMPLOTFONTDIR");
   // if not, use the installed fonts:
   if (!p) p = SIMPLOTFONTDIR;

   temp=(char *)malloc(10+strlen(p));
   strcpy(temp,p);
   strcat(temp,"/");
   strcat(temp,fontname);
   fontw=fopen(temp,"rt");
   if (!fontw)
      P_err(48,temp);
   fscanf(fontw,"%g%d",Xsize,&iso);
   // Xsize: size (in plits) of an X in a font that is 1 plit high
   // iso: true if font may be converted to ISOLatin1 else false
   // read character widths; see postscript program SHOW_WIDTHS
   for (i=0;i<32;i++)
      for (j=32;j<256;j+=32) {
         fscanf(fontw,"%f",widths+i+j);
         *(widths+i+j)*=P_symhig;
      }
   fclose(fontw);
   free(temp);
   return iso;
}

// $Id$
