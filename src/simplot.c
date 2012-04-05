// __________ simplot __________
// Simplot is an interpreter of simplot-like input

#include <simplot.h>
#include <unistd.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <values.h>

#define DELIMITER 1
#define VARIABLE 2
#define NUMBER 3
#define MAXLENNAME 12
#define MAXNUMVAR 200

#define PLarc    	1
#define PLarcm   	1+PLarc
#define PLarcr   	1+PLarcm
#define PLarcrm  	1+PLarcr
#define PLarrow  	1+PLarcrm
#define PLarrowm  	1+PLarrow
#define PLaxes   	1+PLarrowm
#define PLaxfit  	1+PLaxes
#define PLblock  	1+PLaxfit
#define PLblockm 	1+PLblock
#define PLbox    	1+PLblockm
#define PLboxm   	1+PLbox
#define PLclip   	1+PLboxm
#define PLclipm  	1+PLclip
#define PLcolor  	1+PLclipm
#define PLd      	1+PLcolor
#define PLdm     	1+PLd
#define PLdot    	1+PLdm
#define PLend    	1+PLdot
#define PLeye    	1+PLend
#define PLeyem   	1+PLeye
#define PLfill   	1+PLeyem
#define PLfcolor 	1+PLfill
#define PLfont   	1+PLfcolor
#define PLformat 	1+PLfont
#define PLframe  	1+PLformat
#define PLget    	1+PLframe
#define PLhairs	 	1+PLget
#define PLhiss   	1+PLhairs
#define PLhist   	1+PLhiss
#define PLinit   	1+PLhist
#define PLlabels   	1+PLinit
#define PLmess		1+PLlabels
#define PLmvorg  	1+PLmess
#define PLmvorgm 	1+PLmvorg
#define PLot     	1+PLmvorgm
#define PLot3    	1+PLot
#define PLotm3   	1+PLot3
#define PLotm    	1+PLotm3
#define PLotr    	1+PLotm
#define PLotr3   	1+PLotr
#define PLotrm   	1+PLotr3
#define PLotrm3  	1+PLotrm
#define PLpage   	1+PLotrm3
#define PLpgon   	1+PLpage
#define PLpie    	1+PLpgon
#define PLpline  	1+PLpie
#define PLpline3 	1+PLpline
#define PLpolar  	1+PLpline3
#define PLpolarm 	1+PLpolar
#define PLpolc   	1+PLpolarm
#define PLpolf   	1+PLpolc
#define PLpolv   	1+PLpolf
#define PLpoly   	1+PLpolv
#define PLput    	1+PLpoly
#define PLpscomt	1+PLput
#define PLrdl    	1+PLpscomt
#define PLrdx    	1+PLrdl
#define PLrdxy   	1+PLrdx
#define PLrdxyz  	1+PLrdxy
#define PLrdy    	1+PLrdxyz
#define PLrdz    	1+PLrdy
#define PLrect   	1+PLrdz
#define PLrectm  	1+PLrect
#define PLrectr  	1+PLrectm
#define PLrectrm 	1+PLrectr
#define PLreserv	1+PLrectrm
#define PLrotate 	1+PLreserv
#define PLsave   	1+PLrotate
#define PLscale3 	1+PLsave
#define PLset    	1+PLscale3
#define PLshade  	1+PLset
#define PLsize   	1+PLshade
#define PLsmooth 	1+PLsize
#define PLsort   	1+PLsmooth
#define PLsymbol 	1+PLsort
#define PLtext0  	1+PLsymbol
#define PLtext   	1+PLtext0
#define PLu      	1+PLtext
#define	PLum	 	1+PLu
#define PLunclip 	1+PLum
#define PLunsave 	1+PLunclip
#define PLxbar   	1+PLunsave
#define PLybar   	1+PLxbar

#define TESTBND(n)  if ((int)n<=0 || (int)n>narr) P_err(39,P_nu2str(narr))
#define LSTRING 13  // maximum length for routine and file names = 12

char *prog;     // expression to be analyzed
char token[80];
char tok_type;
char expression[80];

typedef char string[LSTRING];
struct stringfloat {
   string name;
   float value;
};
struct stringint {
   string name;
   int value;
};

struct stringint routine[]= {
                               {"plarc",    PLarc
                               },
                               {"plarcm",   PLarcm},
                               {"plarcr",   PLarcr},
                               {"plarcrm",  PLarcrm},
                               {"plarrow",  PLarrow},
                               {"plarrowm", PLarrowm},
                               {"plaxes",   PLaxes},
                               {"plaxfit",  PLaxfit},
                               {"plblock",  PLblock},
                               {"plblockm", PLblockm},
                               {"plbox",    PLbox},
                               {"plboxm",   PLboxm},
                               {"plclip",   PLclip},
                               {"plclipm",  PLclipm},
                               {"plcolor",  PLcolor},
                               {"pld",      PLd},
                               {"pldm",     PLdm},
                               {"pldot",    PLdot},
                               {"plend",    PLend},
                               {"pleye",    PLeye},
                               {"pleyem",   PLeyem},
                               {"plfill",   PLfill},
                               {"plfcolor", PLfcolor},
                               {"plfont",   PLfont},
                               {"plformat", PLformat},
                               {"plframe",  PLframe},
                               {"plget",    PLget},
                               {"plhairs",  PLhairs},
                               {"plhiss",   PLhiss},
                               {"plhist",   PLhist},
                               {"plinit",   PLinit},
                               {"pllabels", PLlabels},
                               {"plmess",   PLmess},
                               {"plmvorg",  PLmvorg},
                               {"plmvorgm", PLmvorgm},
                               {"plot",     PLot},
                               {"plot3",    PLot3},
                               {"plotm3",   PLotm3},
                               {"plotm",    PLotm},
                               {"plotr",    PLotr},
                               {"plotr3",   PLotr3},
                               {"plotrm",   PLotrm},
                               {"plotrm3",  PLotrm3},
                               {"plpage",   PLpage},
                               {"plpgon",   PLpgon},
                               {"plpie",    PLpie},
                               {"plpline",  PLpline},
                               {"plpline3", PLpline3},
                               {"plpolar",  PLpolar},
                               {"plpolarm", PLpolarm},
                               {"plpolc",   PLpolc},
                               {"plpolf",   PLpolf},
                               {"plpolv",   PLpolv},
                               {"plpoly",   PLpoly},
                               {"plput",    PLput},
                               {"plpscomt", PLpscomt},
                               {"plrdl",    PLrdl},
                               {"plrdx",    PLrdx},
                               {"plrdxy",   PLrdxy},
                               {"plrdxyz",  PLrdxyz},
                               {"plrdy",    PLrdy},
                               {"plrdz",    PLrdz},
                               {"plrect",   PLrect},
                               {"plrectm",  PLrectm},
                               {"plrectr",  PLrectr},
                               {"plrectrm", PLrectrm},
                               {"plreserv", PLreserv},
                               {"plrotate", PLrotate},
                               {"plsave",   PLsave},
                               {"plscale3", PLscale3},
                               {"plset",    PLset},
                               {"plshade",  PLshade},
                               {"plsize",   PLsize},
                               {"plsmooth", PLsmooth},
                               {"plsort",   PLsort},
                               {"plsymbol", PLsymbol},
                               {"pltext0",  PLtext0},
                               {"pltext",   PLtext},
                               {"plu",      PLu},
                               {"plum",     PLum},
                               {"plunclip", PLunclip},
                               {"plunsave", PLunsave},
                               {"plxbar",   PLxbar},
                               {"plybar",   PLybar},
                               {"",         MAXINT}
                            };

struct stringfloat var[MAXNUMVAR]= {
                                      {"ANGLE",       ANGLE
                                      },
                                      {"BARS",        BARS},
                                      {"CAPSTYLE",	CAPSTYLE},
                                      {"JOINSTYLE",	JOINSTYLE},
                                      {"CROSS",       CROSS},
                                      {"DASH",        DASH},
                                      {"DASHUNIT",    DASHUNIT},
                                      {"DOWN",        DOWN},
                                      {"ENVELOPE",    ENVELOPE},
                                      {"HEIGHT",      HEIGHT},
                                      {"LINESKIP",	LINESKIP},
                                      {"TRUE",        TRUE},
                                      {"FALSE",       FALSE},
                                      {"GXcopy",      GXcopy},
                                      {"GXxor",       GXxor},
                                      {"A0",           0},
                                      {"A1",          -1},
                                      {"A2",          -2},
                                      {"A3",          -3},
                                      {"A4",          -4},
                                      {"A5",          -5},
                                      {"A6",          -6},
                                      {"A7",          -7},
                                      {"OPAQUETEXT",  OPAQUETEXT},
                                      {"PENDIA",      PENDIA},
                                      {"PLOTMODE",    PLOTMODE},
                                      {"PLOTTER",     PLOTTER},
                                      {"PRECISION",   PRECISION},
                                      {"PS",          PS},
                                      {"PDF",         PDF},
                                      {"PSL",         PSL},
                                      {"PDFL",        PDFL},
                                      {"RECTFILL",    RECTFILL},
                                      {"RECTSTROKE",  RECTSTROKE},
                                      {"RESOLUTION",  RESOLUTION},
                                      {"STICKS",      STICKS},
                                      {"UP",          UP},
                                      {"VERSION",	VERSION},
                                      {"X",           X},
                                      {"XANGLE",      XANGLE},
                                      {"XCROSS",      XCROSS},
                                      {"XGRID",       XGRID},
                                      {"XIN",         XIN},
                                      {"XLOG",        XLOG},
                                      {"XMARK",       XMARK},
                                      {"XPEN",        XPEN},
                                      {"XU2M",        XU2M},
                                      {"XU2P",        XU2P},
                                      {"XSIZE",       XSIZE},
                                      {"XSKIP",       XSKIP},
                                      {"XSQUAR",      XSQUAR},
                                      {"YANGLE",      YANGLE},
                                      {"YCROSS",      YCROSS},
                                      {"YGRID",       YGRID},
                                      {"YIN",         YIN},
                                      {"YLOG",        YLOG},
                                      {"YMARK",       YMARK},
                                      {"YPEN",        YPEN},
                                      {"YU2M",        YU2M},
                                      {"YU2P",        YU2P},
                                      {"YSIZE",       YSIZE},
                                      {"YSKIP",       YSKIP},
                                      {"YSQUAR",      YSQUAR},
                                      {"",            0}
                                   };

float xsize[]={841,594,420,297,210,146,105,74};
float ysize[]={1189,841,594,420,297,210,146,105};
FILE *in=(FILE *)NULL,*input;
float *xar,*yar,*zar;
char **labels;
string_16 *labels16;
int narr=0;
int verbose = 0;

void evaluate(char *s);
void rs(char *str);
void rv(float *v);
void level1(float *result);
void level2(float *result);
void level3(float *result);
void level4(float *result);
void level5(float *result);
void level6(float *result);
void primitive(float *result);
void arith(char o, float *r , float *h);
void putback(void);
void gettoken(void);
void reserve(int n);
int findslot(char *s);
int isdelim(char c);
int isin(char c, char *s);
int iswhite(char c);
float findvar(char *s);
int psplot=FALSE; 	// if true, a plinit(X,..) will be converted to plinit(PS,..)
int pslandscape=FALSE; 	// an X -> PS plot will be made landscape
char plotcommand[15]="lpr XXXXXX";

void plot_portrait(void) {
   psplot=TRUE;
   pldraw();
}

void plot_landscape(void) {
   pslandscape=TRUE;
   plot_portrait();
}

void pldraw() {
   extern int P_kpol;
   extern FILE *P_file;
   extern int P_driver;
   extern Display *P_display;

   char s1[255]="",s2[255]="",s3[255]="",*frc,*ptr;
   double coeff[MXPOLDEG+1];	// for returning polynomial coefficients
   float plar[10]={0,0,0,0,0,0,0,0,0,0}; // float parameters for plformat
   int plaf[10]={0,0,0,0,0,0,0,0,0,0};   // and flags remembering their types
   string rname;
   int m,n,iname=0,i,plotter=-1,spec;
   float a,b,c,d,e,f,g,h,p,q,r;
   FILE *alt=(FILE *)NULL;

   static char format_chars[]="diouxcfegEGXs[";
   int string_specs=12;          // string-specs start here
   int real_specs=6;             // real specs start here

   if (feof(in))
      fseek(in,0,SEEK_SET);		// rewind inputfile
   if ((i=fgetc(in))=='#')
      fscanf(in,"%*[^\n]%*c");    // skip #!....
   else
      ungetc(i,in);

Nextroutine:                   // read name of routine to be executed:
   if (fscanf(input,"%s",s1)==EOF) {
      if (input==in) {
         switch(P_driver) {
            case PS:
               plend();
               if (psplot) {
                  strcat(plotcommand,".eps");
                  system(plotcommand);
               }
               psplot=FALSE;
               return;
            case X:
               XFlush(P_display);
               return;
            case 0:	      	      // may happen if plinit was not called, for example
               exit(0); 	      // if only plpolf, plpolc were used
         }
      } else                    // leave alternate input file
      {
         input = in;
         goto Nextroutine;
      }
   }
   switch (s1[0]) {
      case '#':
         fscanf(input,"%*[^\n]%*c");
         goto Nextroutine;
      case '@':
         if (alt!=NULL)
            fclose(alt);
         if ((alt = fopen(s1+1,"rt")) == NULL)
            P_err(36,s1+1);
         input = alt;
         goto Nextroutine;
   }
   strncpy(rname,s1,LSTRING);
   if (verbose) printf("\n%-8s\t",rname);
   i=0;
   while (routine[i].value!=MAXINT) {
      if (!strcmp(rname,routine[i].name)) {
         iname=routine[i].value;
         goto Execute;
      }
      i++;
   }
   // routine not found; may be an assignment:
   if (strchr(s1,'=')) {
      evaluate(s1);
      goto Nextroutine;
   } else
      P_err(38,rname);

Execute:
   if (plotter==PS)
      fprintf(P_file,"\n%%%-8s\n",rname);

   switch(iname) {
      case PLarc:
         rv(&a);
         rv(&b);
         rv(&c);
         rv(&d);
         rv(&e);
         rv(&f);
         plarc(a,b,c,d,e,(int)f);
         break;
      case PLarcm:
         rv(&a);
         rv(&b);
         rv(&c);
         rv(&d);
         rv(&e);
         rv(&f);
         plarcm(a,b,c,d,e,(int)f);
         break;
      case PLarcr:
         rv(&a);
         rv(&b);
         rv(&c);
         rv(&d);
         plarcr(a,b,c,(int)d);
         break;
      case PLarcrm:
         rv(&a);
         rv(&b);
         rv(&c);
         rv(&d);
         plarcrm(a,b,c,(int)d);
         break;
      case PLarrow:
         rv(&a);
         rv(&b);
         rv(&c);
         rv(&d);
         rv(&e);
         rv(&f);
         rv(&g);
         rv(&h);
         rv(&p);
         rs(s3);
         plarrow(a,b,c,d,e,(int)f!=0,(int)g!=0,(int)h!=0,(int)p!=0,s3);
         break;
      case PLarrowm:
         rv(&a);
         rv(&b);
         rv(&c);
         rv(&d);
         rv(&e);
         rv(&f);
         rv(&g);
         rv(&h);
         rv(&p);
         rs(s3);
         plarrowm(a,b,c,d,e,(int)f!=0,(int)g!=0,(int)h!=0,(int)p!=0,s3);
         break;
      case PLaxes:
         rv(&a);
         rv(&b);
         rv(&c);
         rv(&d);
         rv(&e);
         rv(&f);
         rs(s1);
         rs(s2);
         rs(s3);
         plaxes(a,b,c,d,e,f,s1,s2,s3);
         break;
      case PLaxfit:
         rv(&g);
         rv(&p);
         rv(&q);
         rv(&r);
         rs(s1);
         rs(s2);
         rs(s3);
         TESTBND(g);
         plaxfit(xar,yar,(int)g,p,q,r,s1,s2,s3);
         break;
      case PLblock:
         rv(&a);
         rv(&b);
         rv(&c);
         rv(&d);
         rv(&e);
         rv(&f);
         plblock(a,b,c,d,e,f);
         break;
      case PLblockm:
         rv(&a);
         rv(&b);
         rv(&c);
         rv(&d);
         rv(&e);
         rv(&f);
         plblockm(a,b,c,d,e,f);
         break;
      case PLbox:
         rv(&a);
         rv(&b);
         rv(&c);
         rv(&d);
         rv(&e);
         plbox(a,b,c,d,e);
         break;
      case PLboxm:
         rv(&a);
         rv(&b);
         rv(&c);
         rv(&d);
         rv(&e);
         plboxm(a,b,c,d,e);
         break;
      case PLclip:
         rv(&a);
         rv(&b);
         rv(&c);
         rv(&d);
         plclip(a,b,c,d);
         break;
      case PLclipm:
         rv(&a);
         rv(&b);
         rv(&c);
         rv(&d);
         plclipm(a,b,c,d);
         break;
      case PLcolor:
         rv(&a);
         rv(&b);
         rv(&c);
         plcolor(a,b,c);
         break;
      case PLd:
         rv(&a);
         rv(&b);
         pld(a,b);
         break;
      case PLdm:
         rv(&a);
         rv(&b);
         pldm(a,b);
         break;
      case PLdot:
         rv(&a);
         rv(&b);
         rv(&c);
         pldot(a,b,c);
         break;
      case PLend:
         plend();
         if (verbose) printf("\n");
         exit(0);
         break;
      case PLeye:
         rv(&a);
         rv(&b);
         rv(&c);
         rv(&d);
         rv(&e);
         rv(&f);
         pleye(a,b,c,d,e,f);
         break;
      case PLeyem:
         rv(&a);
         rv(&b);
         rv(&c);
         rv(&d);
         rv(&e);
         rv(&f);
         pleyem(a,b,c,d,e,f);
         break;
      case PLfill:
         plfill();
         break;
      case PLfcolor:
         rv(&a);
         rv(&b);
         rv(&c);
         plfcolor(a,b,c);
         break;
      case PLfont:
         plfont();
         break;
      case PLformat:
         rv(&a);
         rv(&b);
         rs(s1);
         n=0;
         ptr=s1-1;
         spec=FALSE;
         while (*(++ptr)) {
            if (*ptr=='%') {
               if (*(ptr+1)=='%')
                  ptr++; // %% does not start a specification
               else {
                  spec=TRUE; // we are in a specification
                  rv(&r); // so we must read a value
                  if (n>=10)
                     P_err(37,P_nu2str(n)); // too many parameters
               }
               continue;
            }
            if (spec)         // if in a specification
               { if ((frc=strchr(format_chars,*ptr))) // if it's a spec_char
               { i=frc-format_chars; // position in format_chars
                  if (i>=string_specs)
                     P_err(40,""); // no strings permitted
                  if (i<real_specs)   // if int
                  { plaf[n]=1; // remember parameter type
                     plar[n++]=r;
                  } else                // if real
                  {
                     plaf[n]=0; // remember parameter type
                     plar[n++]=r;
                  }
                  spec=FALSE; // this was the end of the spec
               }
            }
         }
         plformat(a,b,s1,
                  plaf[0] ? (int)plar[0]: plar[0],
                  plaf[1] ? (int)plar[1]: plar[1],
                  plaf[2] ? (int)plar[2]: plar[2],
                  plaf[3] ? (int)plar[3]: plar[3],
                  plaf[4] ? (int)plar[4]: plar[4],
                  plaf[5] ? (int)plar[5]: plar[5],
                  plaf[6] ? (int)plar[6]: plar[6],
                  plaf[7] ? (int)plar[7]: plar[7],
                  plaf[8] ? (int)plar[8]: plar[8],
                  plaf[9] ? (int)plar[9]: plar[9]
                 );
         break;
      case PLframe:
         rv(&a);
         rv(&b);
         plframe(a,b);
         break;
      case PLget:
         rv(&a);
         fprintf(stderr,"plget(%s)=%0.8g\n",expression,plget((int)a));
         break;
      case PLhairs:
         rv(&a);
         rv(&b);
         rv(&c);
         rv(&d);
         plhairs(a,b,(int)c,(int)d);
         break;
      case PLhiss:
         rv(&a);
         rv(&b);
         rv(&c);
         rv(&d);
         rv(&e);
         rv(&f);
         rv(&g);
         rv(&h);
         TESTBND(a);
         ;
         plhiss(xar,yar,(int)a,(int)b,(int)c,d,(int)e,f,g,(int)h);
         break;
      case PLhist:
         rv(&a);
         rv(&b);
         rv(&c);
         rv(&d);
         plhist(xar,yar,(int)a,(int)b,(int)c,d);
         break;
      case PLinit:
         rv(&a);
         rs(s1);
         rv(&b);
         if (b>0)
            rv(&c);
         else {
            c=ysize[-(int)b];
            b=xsize[-(int)b];
         }
         rv(&d);
         rv(&e);
         rs(s2);
         rs(s3);
         if (psplot) {
            plend();
            mkstemp(plotcommand+4);
            plinit(pslandscape?PSL:PS,plotcommand+4,A4,d,e,"","");
            break;
         }
         plinit((int)a,s1,b,c,d,e,s2,s3);
         if (plget(PLOTTER)==X) {
            plbutton("Portrait Plot",plot_portrait);
            plbutton("Landscape Plot",plot_landscape);
            plloop();
         }
         break;
      case PLlabels:
         rv(&a);
         rv(&b);
         rv(&c);
         rv(&d);
         rv(&e);
         TESTBND(a);
         pllabels(xar,yar,labels,(int)a,b,c,d,(int)e);
         break;
      case PLmess: // dit is nog niet goed: verwerkt nog geen format!
         rs(s3);
         plmess(s3);
         break;
      case PLmvorg:
         rv(&a);
         rv(&b);
         plmvorg(a,b);
         break;
      case PLmvorgm:
         rv(&a);
         rv(&b);
         plmvorgm(a,b);
         break;
      case PLot:
         rv(&a);
         rv(&b);
         rv(&c);
         plot(a,b,(int)c);
         break;
      case PLot3:
         rv(&a);
         rv(&b);
         rv(&c);
         rv(&d);
         plot3(a,b,c,(int)d);
         break;
      case PLotm3:
         rv(&a);
         rv(&b);
         rv(&c);
         rv(&d);
         plotm3(a,b,c,(int)d);
         break;
      case PLotm:
         rv(&a);
         rv(&b);
         rv(&c);
         plotm(a,b,(int)c);
         break;
      case PLotr:
         rv(&a);
         rv(&b);
         rv(&c);
         plotr(a,b,(int)c);
         break;
      case PLotr3:
         rv(&a);
         rv(&b);
         rv(&c);
         rv(&d);
         plotr3(a,b,c,(int)d);
         break;
      case PLotrm:
         rv(&a);
         rv(&b);
         rv(&c);
         plotrm(a,b,(int)c);
         break;
      case PLotrm3:
         rv(&a);
         rv(&b);
         rv(&c);
         rv(&d);
         plotrm3(a,b,c,(int)d);
         break;
      case PLpage:
         plpage();
         break;
      case PLpie:
         rv(&a);
         labels16=(string_16 *)realloc(labels16,(size_t)a*sizeof(string_16));
         for (i=0;i<a;i++)
            rs(labels16[i]);
         rv(&b);
         rv(&c);
         rv(&d);
         rs(s1);
         rv(&e);
         rs(s2);
         rv(&f);
         plpie(xar,(int)a,labels16,b,c,d,s1,e,s2,f);
         break;
      case PLpgon:
         rv(&a);
         rv(&b);
         rv(&c);
         plpgon(xar,yar,(int)a,(int)b,(int)c);
         break;
      case PLpline:
         rv(&a);
         rs(s1);
         rv(&b);
         TESTBND(a);
         plpline(xar,yar,(int)a,s1,(int)b);
         break;
      case PLpline3:
         rv(&a);
         rs(s1);
         rv(&b);
         TESTBND(a);
         plpline3(xar,yar,zar,(int)a,s1,(int)b);
         break;
      case PLpolar:
         rv(&a);
         rv(&b);
         rv(&c);
         plpolar(a,b,(int)c);
         break;
      case PLpolarm:
         rv(&a);
         rv(&b);
         rv(&c);
         plpolarm(a,b,(int)c);
         break;
      case PLpolc:
         plpolc(coeff);
         fprintf(stderr,"\nexp coeff\n");
         for (i=0; i<=P_kpol; i++)
            fprintf(stderr,"%3d %.22g\n",i,coeff[i]);
         break;
      case PLpolf:
         rv(&a);
         rv(&b);
         TESTBND(a);
         plpolf(xar,yar,(int)a,(int)b);
         break;
      case PLpolv:
         rv(&a);
         fprintf(stderr,"plpolv(%g)=%0.8g\n",a,plpolv(a));
         break;
      case PLpoly:
         rv(&a);
         rv(&b);
         rv(&c);
         rv(&d);
         rv(&e);
         TESTBND(a);
         plpoly(xar,yar,(int)a,(int)b,c,d,(int)e);
         break;
      case PLput:
         rv(&a);
         break;
      case PLpscomt:
         rs(s3);
         plpscomt(s3);
         break;
      case PLrdl:
         rv(&a);
         n = (int)(a+.5);
         reserve(n);
         for (m=0; m<n; m++) {
            rs(s1);
            labels[m]=(char *)realloc(labels[m],strlen(s1));
            strcpy(labels[m],s1);
         }
         break;
      case PLrdx:
         rv(&a);
         n = (int)(a+.5);
         reserve(n);
         for (m=0; m<n; m++)
            rv(&xar[m]);
         break;
      case PLrdxy:
         rv(&a);
         n = (int)(a+.5);
         reserve(n);
         for (m=0; m<n; m++) {
            rv(&xar[m]);
            rv(&yar[m]);
         }
         break;
      case PLrdxyz:
         rv(&a);
         n = (int)(a+.5);
         reserve(n);
         for (m=0; m<n; m++) {
            rv(&xar[m]);
            rv(&yar[m]);
            rv(&zar[m]);
         }
         break;
      case PLrdy:
         rv(&a);
         n = (int)(a+.5);
         reserve(n);
         for (m=0; m<n; m++)
            rv(&yar[m]);
         break;
      case PLrdz:
         rv(&a);
         n = (int)(a+.5);
         reserve(n);
         for (m=0; m<n; m++)
            rv(&zar[m]);
         break;
      case PLrect:
         rv(&a);
         rv(&b);
         rv(&c);
         rv(&d);
         plrect(a,b,c,d);
         break;
      case PLrectm:
         rv(&a);
         rv(&b);
         rv(&c);
         rv(&d);
         plrectm(a,b,c,d);
         break;
      case PLrectr:
         rv(&a);
         rv(&b);
         plrectr(a,b);
         break;
      case PLrectrm:
         rv(&a);
         rv(&b);
         plrectrm(a,b);
         break;
      case PLreserv:
         rv(&a);
         rv(&b);
         rv(&c);
         plreserv(a,b,c);
         break;
      case PLrotate:
         rv(&a);
         plrotate(a);
         break;
      case PLsave:
         plsave();
         break;
      case PLscale3:
         rv(&a);
         rv(&b);
         rv(&c);
         rv(&d);
         rv(&e);
         rv(&f);
         rv(&g);
         rv(&h);
         rv(&p);
         plscale3(a,b,c,d,e,f,g,h,p);
         break;
      case PLset:
         rv(&a);
         rv(&b);
         plset((int)a,b);
         break;
      case PLshade:
         rv(&a);
         rv(&b);
         rv(&c);
         rv(&d);
         plshade(xar,yar,(int)a,b,c,(int)d);
         break;
      case PLsize:
         rs(s3);
         fprintf(stderr,"plsize(%s)=%0.8g\n",s3,plsize(s3));
         break;
      case PLsmooth:
         rv(&a);
         rv(&b);
         TESTBND(a);
         plsmooth(yar,(int)a,(int)b);
         break;
      case PLsort:
         rv(&a);
         n=abs((int)a);
         TESTBND(a);
         plsort(xar,yar,(int)a);
         break;
      case PLsymbol:
         rv(&a);
         plsymbol((int)a);
         break;
      case PLtext0:
         rs(s3);
         pltext0(s3);
         break;
      case PLtext:
         rs(s3);
         pltext(s3);
         break;
      case PLu:
         rv(&a);
         rv(&b);
         plu(a,b);
         break;
      case PLum:
         rv(&a);
         rv(&b);
         plum(a,b);
         break;
      case PLunclip:
         plunclip();
         break;
      case PLunsave:
         plunsave();
         break;
      case PLxbar:
         rv(&a);
         rv(&b);
         plxbar(a,b);
         break;
      case PLybar:
         rv(&a);
         rv(&b);
         plybar(a,b);
         break;
      default:
         P_err(38,rname);
   }
   goto Nextroutine;
}

// _________rs__________
// Read string from file input;
// string may contain white space by enclosing it in ""'s.

void rs( char *str) {
   extern FILE *input;
   char *s=str;
   do
      *str=fgetc(input); // get next non -white space character
   while (strchr(" \t\n",*str));
   if (*str=='"') {
      str--;
      do
         *(++str)=fgetc(input);
      while (*str!='"');
   } else {
      do
         *(++str)=fgetc(input);
      while (!strchr(" \t\n",*str));
   }
   *str=0;
   str=s;
   if (verbose) printf("\"%s\"\t",s);
}

// _________rv__________
// Read float from file input;
// value may be an expression

void rv(float *v) {
   extern FILE *input;
   extern char *prog;
   extern char expression[80];

   prog = expression;
try_again:
   fscanf(input,"%s",expression);
   if (*expression=='#') {
      fscanf(input,"%*[^\n]");    // skip rest of line if # is found
      goto try_again;
   }
   gettoken();
   if (!*token) {
      P_err(31,"");
      return;
   }
   level1(v);
   if (verbose) printf("%g\t",*v);
}
void evaluate(char *s) {
   extern char *prog;
   float dummy;

   prog = s;
   gettoken();
   if (!*token) {
      P_err(31,"");
      return;
   }
   level1(&dummy);
   if (verbose) printf("%g\t",dummy);
}

// __________ level1 __________
// process an assignment statement

void level1(float *result) {
   int slot,ttok_type;
   char temp_token[80];

   if (tok_type==VARIABLE)       // save old token
   { strcpy(temp_token,token);
      ttok_type = tok_type;
      slot = findslot(token);
      gettoken();
      if (*token != '=') {
         putback();                // return current token
         strcpy(token,temp_token); // restore old token - not assignment
         tok_type = ttok_type;
      } else {
         gettoken();               // get next part of expression
         level2(result);
         var[slot].value = *result;
         return;
      }
   }
   level2(result);
}

// __________ findslot __________
// find index for name in var[].name
// if name does not exist, a new entry is created

int findslot(char *s) {
   int i=0;
   while (*var[i].name) {
      if (!strcmp(var[i].name,s))
         return i;
      i++;
   }

   if (i<MAXNUMVAR)              // create new variable
   { strcpy(var[i].name,s);
      var[i++].value = 0;
      *var[i].name='\0';          // replace empty-string marker
      return i-1;
   } else {
      P_err(32,P_nu2str(MAXNUMVAR));
      exit(1);
   }
   return 0;
}

// __________ level2 __________
// add or subtract two terms

void level2(float *result) {
   float hold;
   register char op;

   level3(result);
   while((op = *token) == '+' || op == '-') {
      gettoken();
      level3(&hold);
      arith(op,result,&hold);
   }
}

// __________ level3 __________
// multiply or divide two factors

void level3(float *result) {
   float hold;
   register char op;

   level4(result);
   while((op = *token) == '*' || op == '/' || op == '%') {
      gettoken();
      level4(&hold);
      arith(op,result,&hold);
   }
}

// __________ level4 __________
// process integer exponent

void level4(float *result) {
   float hold;

   level5(result);
   if (*token == '^') {
      gettoken();
      level4(&hold);
      arith('^',result,&hold);
   }
}

// __________ level5 __________
// unary + or -

void level5(float *result) {
   register char op;

   op = 0;
   if (((tok_type == DELIMITER ) && *token == '+') || *token == '-') {
      op = *token;
      gettoken();
   }
   level6(result);
   if (op=='-')
      *result = -(*result);
}

// __________ level6 __________
// process parenthesized expression

void level6(float *result) {
   if ((*token == '(') && (tok_type == DELIMITER)) {
      gettoken();
      level1(result);
      if (*token != ')')
         P_err(30,"");
      gettoken();
   } else
      primitive(result);
}


// __________ primitive __________
// find value if number or variable

void primitive(float *result) {
   switch(tok_type) {
      case VARIABLE:
         *result = findvar(token);
         gettoken();
         return;
      case NUMBER:
         *result = atof(token);
         gettoken();
         return;
      default:
         P_err(29,"");
   }
}

// __________ arith __________
// perform the specified arithmic

void arith(char o, float *r , float *h) {
   register int t,ex;
   switch(o) {
      case '-':
         *r -= *h;
         break;
      case '+':
         *r += *h;
         break;
      case '*':
         *r *= *h;
         break;
      case '/':
         *r /= *h;
         break;
      case '%':
         t = (int)((*r)/(*h));
         *r -= t*(*h);
         break;
      case '^':
         ex = (int)(*r);
         if (*h==0) {
            *r = 1;
            break;
         }
         for (t = (int)(*h-1);t>0;--t)
            *r = (*r)*ex;
         break;
   }
}

// __________ putback __________
// return a token to its resting place

void putback() {
   char *t;
   t = token;
   for (;*t;t++)
      prog--;
}

// __________ findvar __________
// find the value of a variable

float findvar(char *s) {
   if (!isalpha(*s)) {
      P_err(30,"");
      return 0;
   }
   return var[findslot(s)].value;
}

// __________ get_token __________
// return token from the input string

void gettoken() {
   register char *temp;

   tok_type = 0;
   temp = token;

   while (iswhite(*prog))
      ++prog; // skip over white space

   if (isin(*prog,"+-*/%^=()")) {
      tok_type = DELIMITER;
      *temp++ = *prog++;
   } else if (isalpha(*prog)) {
      while (!isdelim(*prog)) {
         if (temp-token == MAXLENNAME) {
            P_err(33,prog);
            exit(1);
         }
         *temp++ = *prog++;
      }
      tok_type = VARIABLE;
   } else if (isdigit(*prog) || *prog == '.') {
      while (!isdelim(*prog))
         *temp++ = *prog++;
      if (isin(*prog,"+-"))
         if (isin(*(prog-1),"Ee")) {
            *temp++ = *prog++;
            while (!isdelim(*prog))
               *temp++ = *prog++;
         }
      tok_type = NUMBER;
   }
   *temp = '\0';
}
// __________ iswhite __________
// return TRUE if space or tab

int iswhite(char c) {
   return ((c==' ' || c==9) ? 1: 0);
}
// __________ isdelim __________
// return TRUE if delimiter ( +-* /^%() TAB SPACE NULL RETURN )

int isdelim(char c) {
   return ((isin(c," +-/*^%=()") || c=='\r' || c==9 || c==0) ? 1: 0);
}
// __________ is_in __________
// return TRUE if character is in string

int isin(char c, char *s) {
   while (*s)
      if (*s++ == c)
         return 1;
   return 0;
}

void reserve(int n) {
   if (n>narr) {
      narr=n;
      labels=(char **)realloc(labels,(size_t)n*sizeof(char *));
      xar=(float *)realloc(xar,(size_t)n*sizeof(float));
      yar=(float *)realloc(yar,(size_t)n*sizeof(float));
      zar=(float *)realloc(zar,(size_t)n*sizeof(float));
      if (zar==NULL)
         plexit("simplot: failed to allocate array-memory");
   }
}

void help(void) {
  printf("%s\n","Usage: simplot [options] [input file]\n"
                "Without input file, commands are expected on stdin\n"
                "options: -h : print this help\n"
                "         -v : be verbose\n" );
  exit(0);
}

int main(int argn,char *argv[]) {
   extern float P_version;
   int i = 0;
   int nonopt= 0;
   in=input=stdin;
   while (++i < argn) {
     if (!strcmp(argv[i],"-h")) {
       help();
     } else if (!strcmp(argv[i],"-v")) {
        verbose = 1;
     } else {
       if (nonopt++ > 1 ) {
         fprintf(stderr,"Too many arguments\n");
         help();
       } 
       if (!(in=input=fopen(argv[i],"rt"))) {
         fprintf(stderr,"File %s could not be opened!\n",argv[i]);
         exit(1);
       }
     }
   }
   if (verbose) {
     printf("Simplot version %.2f\n",P_version);
     if (in == stdin ) { 
        printf("reading from stdin\n");
     } else {
        printf("reading from %s\n",argv[i-1]);
     }
   }
   pldraw();
   if (verbose) printf("\nSimplot finished\n");
   exit(0);
}

// $Id$
