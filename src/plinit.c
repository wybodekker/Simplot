#include <unistd.h>

#include <simplot.h>
#include <string.h>
#include "externs.h"

// __________ P_end: at exit, calls plend if necessary ___________
void P_end(void) {
   if (!P_ended)
      plend();
}

void P_quit(void) {
   plend();
   exit(0);
}

void plinit(int drvr,char *file,
            float xsize,float ysize,
            float xorg, float yorg,
            char *fnt0, char *fnt1) {
   char *temp;
   P_style=
      P_last_style= UP;
   P_border=
      P_xyflag=
         P_ysquar=
            TRUE;
   P_hor_on=
      P_vert_on=
         P_dashing=
            P_cross=
               P_center=
                  P_fill=
                     P_ended=
                        P_eyeset=
                           P_pdf =
                              P_point=
                                 P_print=
                                    P_xgrid=
                                       P_xsquar=
                                          P_ygrid=
                                             FALSE;

   P_angle=0;
   P_blue=0;
   P_d2=0;
   P_d3=0;
   P_d3d3=0;
   P_dxup=0;
   P_dyup=0;
   P_exc=0;
   P_excplus=0;
   P_excmin=0;
   P_green=0;
   P_listevents=0;
   P_pagnum=0;
   P_pndia_actual=0;
   P_capstyle=1;
   P_capstyle_actual=-1;
   P_joinstyle_actual=-1;
   P_red=0;
   P_xangle=0;
   P_xbas0=0;
   P_xbase=0;
   P_xcross=0;
   P_xdis=0;
   P_xeye=0;
   P_xfocus=0;
   P_xlog=0;
   P_xmark=0;
   P_xorg=xorg;
   P_xorig=0;
   P_xpen3=0;
   P_xpen=0;
   P_xskip=0;
   P_xcliplo=0;
   P_ybas0=0;
   P_ybase=0;
   P_ycross=0;
   P_ydis=0;
   P_yeye=0;
   P_yfocus=0;
   P_ylog=0;
   P_ymark=0;
   P_yorg=yorg;
   P_yorig=0;
   P_ypen3=0;
   P_ypen=0;
   P_yskip=0;
   P_ycliplo=0;
   P_zdis=0;
   P_zeye=0;
   P_zfocus=0;
   P_zorg=0;
   P_zpen3=0;
   P_precision=		6;

   P_lineskip=		2;
   P_text_transparant=	3;
   P_blue_fill=
      P_green_fill=
         P_red_fill=
            P_xin =		-1;
   P_yangle=		90;
   P_xbboxhi=
      P_ybboxhi=
         -MAXFLOAT;
   P_mode=		GXcopy;
   P_xbboxlo=
      P_ybboxlo=
         MAXFLOAT;
   P_yin=1;
   P_curfont=1;
   P_xscale=1;
   P_yscale=1;
   P_zscale=1;

   P_driver=	drvr;
   P_symhig=SYMHIG;	// must be here for call of P_font!
   atexit(P_end); // exit recovery calling plend
   P_widths0 = (float *)calloc(256,sizeof(float));
   P_widths1 = (float *)calloc(256,sizeof(float));
   P_stackptr = (float *)calloc(STACKSIZE,sizeof(float));
   // get stack memory for plsave/plunsave
   if (!P_stackptr)
      P_err(15,""); // stack allocation failure
   P_stacktop = P_stackptr;
   P_stackbottom = P_stacktop+STACKSIZE-1;
   if (P_driver == PDFL) {
      P_driver=PSL;
      P_pdf=TRUE;
   }
   if (P_driver == PDF) {
      P_driver=PS;
      P_pdf=TRUE;
   }
   switch(P_driver) {
      case PSL:
         P_driver=PS;
         P_landsc=TRUE;
      case PS:
         P_ppmm = DOTSPERINCH/25.4;
         P_xsize = xsize*P_ppmm;
         P_ysize = ysize*P_ppmm;
         P_font0=strlen(fnt0)?fnt0:"H";
         P_font1=strlen(fnt1)?fnt1:"S";
         if (P_landsc)
            P_swap(&P_xsize,&P_ysize);

         // first we create the simpltps command, which will also contain the
         // plotfile's name. simpltps is an external program which will create
         // the plotfile and write the PostScript header to it

         temp=(char *)malloc(1024);
         sprintf(temp,"simpltps %s %d %s %d %g %d ",
                 P_font0,P_font(P_font0,P_widths0,&P_Xsize0),
                 P_font1,P_font(P_font1,P_widths1,&P_Xsize1),
                 P_landsc?P_ysize:0,
                 P_landsc?90:0
                );

         // the simplts command is not yet complete: we will have to add the
         // name of the plotfile.
         // If an empty name was given it should effectively be
         // stdout. However, we must then make an intermediate temporary file and
         // copy it to stdout when we arrive in plend, since plend will have to
         // write bounding box information in the start of the finished plotfile

         P_filter=!*file; // tells plend to copy the plotfile to stdout
         if (P_filter) {
            strcpy(P_plotfilename,"/tmp/XXXXXX");
            mkstemp(P_plotfilename);
         } else {
            strcpy(P_plotfilename,file);
            strcat(P_plotfilename,".eps");    // append standard extension
         }
         strcat(temp,P_plotfilename);

         // now create the plotfile and write its header:
         system(temp);

         // and open it for append:
         if (!(P_file = fopen(P_plotfilename,"r+")))
            P_err(47,P_plotfilename);
         fseek(P_file,0L,SEEK_END);
         free(temp);

         break;
      case X:
	 P_err(50,"xyz");
         P_ppmm = SCREEN_PIXELS_PER_MM;
         P_xsize = xsize*P_ppmm;
         P_ysize = ysize*P_ppmm;
         P_font0=strlen(fnt0)?fnt0:"-*-fixed-*-*-*-*-14-*-*-*-*-*-*-*";
         P_font1=strlen(fnt1)?fnt1:"-*-symbol-medium-r-*-*-14-*-*-*-*-*-*-*";
         xv_init(0);		// Connect to X server
         P_frame = xv_create(0,FRAME,
                             FRAME_LABEL,	file,
                             XV_WIDTH,       (int)P_xsize,
                             XV_HEIGHT,      25,
                             NULL);
         P_panel = xv_create(P_frame,PANEL,
                             PANEL_ITEM_X_GAP,		2,
                             PANEL_ITEM_Y_GAP,		2,
                             NULL);
         xv_create(P_panel,PANEL_BUTTON,
                   PANEL_LABEL_STRING,	"Quit",
                   PANEL_NOTIFY_PROC,	P_quit,
                   NULL);
         P_canvas = (Canvas)xv_create(P_frame, CANVAS,
                                      XV_WIDTH,               (int)P_xsize,
                                      XV_HEIGHT,              (int)P_ysize,
                                      CANVAS_X_PAINT_WINDOW,  FALSE,
                                      CANVAS_REPAINT_PROC,    pldraw,
                                      NULL);
         window_fit(P_frame);
         P_display=(Display *)xv_get(P_frame,XV_DISPLAY);
         P_colormap   = DefaultColormap(P_display, DefaultScreen(P_display));
         xv_set(canvas_paint_window(P_canvas),
                WIN_EVENT_PROC,         P_event, // see definition in P_event.h and simplot.h
                WIN_CONSUME_EVENTS,
                KBD_USE, KBD_DONE,
                LOC_WINENTER, LOC_DRAG,
                WIN_ASCII_EVENTS, WIN_MOUSE_BUTTONS, NULL,
                NULL);
         P_menu=xv_create(0,MENU,
                          MENU_TITLE_ITEM, "Simplot",
                          MENU_ACTION_ITEM, "Quit", P_quit,
                          NULL);
         P_gc=DefaultGC(P_display,DefaultScreen(P_display));
         P_win=xv_get(canvas_paint_window(P_canvas),XV_XID);

         break;
      default:
         P_err(12,P_nu2str(P_driver));
   }
   P_xmessage=P_xsize/2;
   P_ymessage=P_ysize-3;
   P_symhig=	SYMHIG*P_ppmm;
   P_dashplits=	P_ppmm;
   P_curdash=	DOWN;
   P_last_height=-1;

   plfont();
   plpage();
   plunclip();
}

