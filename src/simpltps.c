#include <simpltsy.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <simpltfn.h>
// simpltps - generate header for plotfile
// parameters:
// 1 fontname
// 2 1 if font is to be reencoded to ISOLatin1
// 3 alternate fontname
// 4 1 if alternate font is to be reencoded to ISOLatin1
// 5 translation in x-direction ( nonzero for landscape option)
// 6 rotation
// 7 name of the plotfile

int nfile=0, file[3]={0,0,0};
typedef struct {
   char in[9];
   char out[32];
}
str8to32;
str8to32 tab[]={
                  {"A",     "Artist"},
                  {"AB",    "Artist-Bol**d"},
                  {"T",     "Triplex"},
                  {"AGB",   "AvantGarde-Book"},
                  {"AGBO",  "AvantGarde-BookOblique"},
                  {"AGD",   "AvantGarde-Demi"},
                  {"AGDO",  "AvantGarde-DemiOblique"},
                  {"BD",    "Bookman-Demi"},
                  {"BDI",   "Bookman-DemiItalic"},
                  {"BL",    "Bookman-Light"},
                  {"BLI",   "Bookman-LightItalic"},
                  {"C",     "Courier"},
                  {"CB",    "Courier-Bold"},
                  {"CBO",   "Courier-BoldOblique"},
                  {"CO",    "Courier-Oblique"},
                  {"H",     "Helvetica"},
                  {"HB",    "Helvetica-Bold"},
                  {"HN",    "Helvetica-Narrow"},
                  {"HNB",   "Helvetica-Narrow-Bold"},
                  {"HNBO",  "Helvetica-Narrow-BoldOblique"},
                  {"HNO",   "Helvetica-Narrow-Oblique"},
                  {"HO",    "Helvetica-Oblique"},
                  {"NCSB",  "NewCenturySchlbk-Bold"},
                  {"NCSBI", "NewCenturySchlbk-BoldItalic"},
                  {"NCSI",  "NewCenturySchlbk-Italic"},
                  {"NCSR",  "NewCenturySchlbk-Roman"},
                  {"PB",    "Palatino-Bold"},
                  {"PBI",   "Palatino-BoldItalic"},
                  {"PI",    "Palatino-Italic"},
                  {"PR",    "Palatino-Roman"},
                  {"S",     "Symbol"},
                  {"TB",    "Times-Bold"},
                  {"TBI",   "Times-BoldItalic"},
                  {"TI",    "Times-Italic"},
                  {"TR",    "Times-Roman"},
                  {"ZCMI",  "ZapfChancery-MediumItalic"},
                  {"ZD",    "ZapfDingbats"}
               };

char *name(char *code) {
   int i;
   for (i=0;i<(int)(sizeof(tab)/sizeof(tab[0]));i++)
      if (!strcmp(tab[i].in,code)) {
         if (i<3)
            file[i]=1; // corresponding .ps file must be copied
         return tab[i].out;
      }
   return 0;
}
int main(int argc, char *argv[]) {
   char *c,*orient,*font0,*font1,line[100];
#ifdef msdos

   char *filename[3]={"\\ar",
                      "\\arbo",
                      "\\tr"};
#else

   char *filename[3]={"/ar",
                      "/arbo",
                      "/tr"};
#endif

   char pathname[256];
   int i;
   FILE *in,*out;
   time_t t=time((time_t)NULL);
   if (argc!=8) {
      fprintf(stderr,"%s: illegal parameter count\n",argv[0]);
      exit(1);
   }
   font0=name(argv[1]);
   font1=name(argv[3]);
   if (atoi(argv[6]) == 90)
      orient="Landscape";
   else
      orient="Portrait";
   out=*argv[7] ? fopen(argv[7],"w") : stdout;
   if (!out) {
      fprintf(stderr,"simpltps: could not open %s for output\n",argv[7]);
      exit(10);
   }

   fprintf(out,
           "%%!PS-Adobe-3.0\n"
           "%%%%BoundingBox:                                        \n"
           "%%%%Creator: Simplot plot package\n"
           "%%%%CreationDate: %s\n"
           "%%%%Orientation: %s\n"
           "%%%%BeginSetup\n"
           "/simscale %g def /simx %s def /simrot %s def\n"
           "/newfont { exch findfont exch scalefont setfont } def\n",
           ctime(&t),
           orient,
           72./DOTSPERINCH,
           argv[5],
           argv[6]
          );

   if (atoi(argv[2])!=0)
      fprintf(out,
              "/%s findfont\n"
              "dup length dict begin\n"
              "{ 1 index /FID ne {def} {pop pop} ifelse} forall\n"
              "  /Encoding ISOLatin1Encoding def\n"
              "  currentdict\n"
              "end\n"
              "/%s-iso exch definefont pop\n"
              "/font0 {/%s-iso} def\n",
              font0,font0,font0
             );
   else
      fprintf(out,"/font0 {/%s} def\n",font0);

   if (atoi(argv[4])!=0)
      fprintf(out,
              "/%s findfont\n"
              "dup length dict begin\n"
              "{ 1 index /FID ne {def} {pop pop} ifelse} forall\n"
              "  /Encoding ISOLatin1Encoding def\n"
              "  currentdict\n"
              "end\n"
              "/%s-iso exch definefont pop\n"
              "/font1 {/%s-iso} def\n",
              font1,font1,font1
             );
   else
      fprintf(out,"/font1 {/%s} def\n",font1);

   fprintf(out,
           "/bp {simscale simscale scale simx 0 translate simrot rotate 1 setlinejoin 1 setlinecap 0 0 m} def\n"
           "/m /moveto load def\n"
           "/d /rlineto load def\n"
           "/f {currentpoint fill m} def\n"
           "/n /newpath load def\n"
           "/g /gsave load def\n"
           "/h /showpage load def\n"
           "/i /fill load def\n"
           "/l /setlinewidth load def\n"
           "/r /grestore load def\n"
           "/s {currentpoint stroke m} def\n"
           "/sd {0 setdash 0 setlinecap} def\n"
           "/ss {[] 0 setdash 1 setlinecap} def\n"
           "/t /stroke load def\n"
           "/u /rmoveto load def\n"
           "/w /show load def\n"
           "%% level 1 versions for /rectfill and /rectstroke by L.C.Willemsens:\n"
           "/rectfill { gsave newpath 4 2 roll moveto 1 index 0 rlineto 0 exch\n"
           "            rlineto neg 0 rlineto closepath fill grestore } def\n"
           "/rectstroke { gsave newpath 4 2 roll moveto 1 index 0 rlineto 0 exch\n"
           "              rlineto neg 0 rlineto closepath stroke grestore } def\n"
           "/cb {g dup true charpath pathbbox 2 index sub exch 3 index sub exch\n"
           "     1 1 1 setrgbcolor rectfill r\n"
           "    } def\n"
           "/af {font1 symsize newfont w font0 symsize newfont} def\n"
           "/lf {currentfont .666667 scalefont setfont\n"
           "     0 symsize 4 div neg rmoveto\n"
           "     w currentfont 1.5 scalefont setfont\n"
           "     0 symsize 4 div rmoveto\n"
           "    } def\n"
           "/uf {currentfont .666667 scalefont setfont\n"
           "     0 symsize 2 div rmoveto\n"
           "     w currentfont 1.5 scalefont setfont\n"
           "     0 symsize 2 div neg rmoveto\n"
           "    } def\n"
          );

   for (i=0;i<3;i++)
      if (file[i]) {
         strcpy(pathname,SIMPLOTFONTDIR);
         strcat(pathname,filename[i]);
         in=fopen(pathname,"r");
         do {
            c=fgets(line,100,in);
            if (c)
               fputs(line,out);
         } while (c);
      }

   fprintf(out,
           "%%%%EndSetup\n\n"
          );
   exit(0);
}

// $Id$
