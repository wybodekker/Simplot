#include <simplot.h>
#define LVALUE (fabs(value)>MINFLOAT)
// TRUE if value!=0

void plset(int name,float value) {
   extern float
      P_red,P_green,P_blue,P_capstyle,P_joinstyle,
      P_angle,P_ppmm,P_symhig,P_dashplits,P_pndia,P_lineskip,
      P_xangle,P_xcross,P_yangle,P_ycross,P_xmark,P_ymark;
   extern int
      P_driver,P_border,P_fill,P_cross,P_xin,P_xlog,P_xgrid,P_mode,
      P_text_transparant,P_xsquar,P_yin,P_ylog,P_ygrid,P_ysquar,P_xskip,
      P_yskip,P_precision,P_listevents,P_print;
   extern FILE		*P_file;
   extern float		*P_widths0;
   extern float		*P_widths1;
   extern float P_last_height;
#ifdef linux

   extern Display     	*P_display;
   extern GC		P_gc;
   extern XFontStruct    *P_font_info;
   char s3[3],temp[]="-adobe-helvetica-medium-r-*-*-  -*-*-*-*-*-*-*";
   static short xsizes[]={0,2,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,24,25,26,30,33,34,40,50,60,-1};
#endif

   int i,j;
   float factor;

   if (P_ppmm==0)
      P_err(11,"");
   switch (name) {
      case HEIGHT:
         if (value==P_last_height)
            return;
         P_last_height=value;
         switch(P_driver) {
            case PS:
               factor=value*P_ppmm/P_symhig;
               P_symhig*=factor;
               for (i=0;i<256;i++) {
                  P_widths0[i]*=factor;
                  P_widths1[i]*=factor;
               }
               fprintf(P_file,"currentfont %g scalefont setfont\n/symsize symsize %g mul def\n",factor,factor);
               break;
#ifdef linux

            case X:
#define MM2PT 4.444
#define PT2PLIT .76

               j=ROUND(value*MM2PT); // pointsize; now look for nearest available size
               i=0;
               while (xsizes[i]<j && xsizes[i+1]>0)
                  i++;
               j=xsizes[(xsizes[i]-j)<(j-xsizes[i-1])?i:i-1];
               sprintf(s3,"%02d",j);
               memcpy(strchr(temp,' '),s3,2);
               XFreeFont(P_display,P_font_info);
               P_font_info=XLoadQueryFont(P_display,temp);
               XSetFont(P_display,P_gc,P_font_info->fid);
               P_symhig=j*PT2PLIT+1;
               break;
#endif

         }
         P_set();
         break;
      case ANGLE:
         P_angle = P_xangle+value;
         while (P_angle<0)
            P_angle+=360;
         P_angle=fmod(P_angle,360);
         P_set();
         break;
      case JOINSTYLE:
         P_joinstyle=value;
         break;
      case CAPSTYLE:
         P_capstyle=value;
         break;
      case RECTSTROKE:
         P_border = LVALUE;
         break;
      case CROSS:
         P_cross = LVALUE;
         break;
      case DASHUNIT:
         P_dashplits=P_ppmm*value;
         break;
      case RECTFILL:
         P_fill=LVALUE;
         break;
      case LEVENTS:
         P_listevents=LVALUE;
         break;
      case LINESKIP:
         P_lineskip=value;
         break;
      case OPAQUETEXT:
         P_text_transparant=(LVALUE)?0:3;
         break;
      case PRINT:
         P_print = LVALUE;
         break;
      case XCROSS:
         P_xcross = value;
         break;
      case YCROSS:
         P_ycross = value;
         break;
      case XGRID:
         P_xgrid = LVALUE;
         break;
      case YGRID:
         P_ygrid = LVALUE;
         break;
      case XLOG:
         P_xlog = (LVALUE)?-1:0;
         break;
      case YLOG:
         P_ylog = (LVALUE)?-1:0;
         break;
      case XANGLE:
         P_angle += value-P_xangle;
         P_xangle = value;
         P_set();
         break;
      case YANGLE:
         P_yangle = value;
         P_set();
         break;
      case XIN:
         P_xin = (LVALUE)?1:-1;
         break;
      case YIN:
         P_yin = (LVALUE)?-1:1;
         break;
      case XSQUAR:
         P_xsquar = LVALUE;
         break;
      case YSQUAR:
         P_ysquar = LVALUE;
         break;
      case XMARK:
         P_xmark = value;
         break;
      case YMARK:
         P_ymark = value;
         break;
      case XSKIP:
         P_xskip = (int)value;
         break;
      case YSKIP:
         P_yskip = (int)value;
         break;
      case PRECISION:   // alleen in plaxes gebruikt; zin ervan even niet duidelijk...
         P_precision = (int)value;
         break;
      case PLOTMODE:
#ifdef linux

         if (P_driver!=X)
            break;
         if (P_mode==value)
            break;
         XSetFunction(P_display,P_gc,(P_mode=(int)value));
         // set color again; the values of P_red etc. won't
         // change but if P_mode is now GXxor, then XSetForeground
         // will be called with 1-P_red etc.:

         plcolor(P_red,P_green,P_blue);
#endif

         break;
      case PENDIA:
         P_pndia=value*P_ppmm;
         break;
      default:
         P_err(17,P_nu2str(name)); // unknown type
   }
}

// $Id$
