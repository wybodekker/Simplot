#include <simplot.h>

// __________ P_ax ___________
// plots an axis of zlen system units long in direction zang.
// zin=1: text and numbers above, zin=-1: below axis.
// square=0: numbers are plotted parallel to axis;
//        1: if zin=1 then square to else square from axis.
// if gr, grid lines (alen system units long) are plotted.
// if zlog==1, logarithmic axis is plotted.
// if zmark>0, a scale mark is plotted at multiple values of zmark.
// if zskip>0, number is plotted at each zskip-th scale mark.
// if zlen<0, only scale P_factor (P_sx) is calculated.

void P_ax(float zmi,
          float zma,
          float zlen,
          float zang,
          float zmark,
          int zskip,
          float amin,
          float amax,
          float aorig,
          float alen,
          float aang,
          int zin,
          int square,
          int gr,
          int zlog,
          char *text,
          int isix) {
   extern float P_dashplits,P_angle,P_sx,P_sy,P_symhig,P_ppmm,P_xangle,P_xorig, P_yangle;
   extern float P_red,P_green,P_blue;
   extern int P_precision;
   double z,d,fl,p,q,r,rverse,sk,skd,skip,ssx,zmax,zmin,zmk,strpos;
   float symwid=plsize("0")*P_ppmm,zero,symw,symh,long_tick,short_tick;
   int iskc,m,n,ndot;

   if (P_ppmm==0)
      P_err(11,"");
   if (zlen==0 || zmi==zma)
      return;
   ssx=fabs(zlen)*P_ppmm/(zma-zmi);  // final scale P_factor
   symw=MAX(symwid,1);
   symh=MAX(P_symhig,1);
   // prevents problems when symbol size==0

   if (zlen>0) {
      zmin=zmi;
      zmax=zma;
      rverse=1;
      if (zmin>=zmax) {             // positive direction reversed
         zmin=-zmin;
         zmax=-zmax;
         rverse=-rverse;
         P_xorig=-P_xorig;
      }
      P_sx=zlen*P_ppmm/(zmax-zmin); // scale factor for use in P_ax
      P_sy=1;                       // in y-direction plotting is in plits
      P_xangle=zang;
      P_yangle=zang+90;
      P_angle=P_xangle-((square) ? 90 : 0);
      P_set();

      // tick lengths; sign determines direction:
      short_tick=symh*zin/3;  // length of short scale mark in plits
      long_tick=short_tick*2; // length of long scale mark in plits
      fl=0;          // power of 10 for nrs between 10**(- and +P_precision)
      zmk=zmark;     // if !=0, distance between scale marks

      // *********************************************************************
      // calculation of distance between numbers; >= two spaces must be allowed
      // *********************************************************************

      m=(int)log10(MAX(fabs(zmin),fabs(zmax)));
      // maximum number of digits before decimal point
      if (abs(m)>=P_precision) { // power of 10 required after last number
         fl=m;                    // power of 10
         p=pow(10,m);            // factor to bring values within limits
         m=0;
         zmin/=p;
         zmax/=p;
         P_xorig/=p;
         zmk/=p;
         P_sx*=p;
      }
      zero=pow(10,m)*1.e-10; // values<zero are considered 0

      d=MAX(zmk,zlog); 	// automatic distance between scale marks (d)
      skip=MAX(zskip,1); 	// for log axes, distance should be at least 1
      iskc=-1;            // skip counter
      n=ROUND(log10(symw/P_sx)); // minimum number of digits required for number
L25:
      if (zmk==0) {
         d=MAX(pow(10,n),zlog);
         n++;
         if (!zskip || zskip==10000)
            skip=1;
      }
L30:
      // number of digits after decimal point is increased
      // until a nice number is found at a scale mark.
      for (p=skip*d,ndot=0;;) {
         if (fabs(fmod(p,1))>.02 || p<.99) {
            p*=10;
            ndot++;
            if (ndot==1)
               ndot=2;
            else if (ndot>=10)
               break;
         } else
            break;
      }

      p=(square) ? 4*symh:(m+ndot+5+zlog)*symw;
      // 19960524:                  ^
      // changed this from 3 to 5 to get more space between numbers
      if (p>=skip*d*P_sx) {
         if (!zskip || zskip==10000) {
            skip +=skip;
            iskc++;
            if (iskc<0)
               goto L25;
            else if (!iskc)
               goto L30;
            iskc=-2;
            skip*=1.25;
            goto L30;
         }
         if (zmk==0)
            goto L25; // if scale graduation completely fixed by caller, go on
      }

      // search for divisor of skip; each skd-th scale mark is extra long
      if (zskip==10000)
         skip=10001;             // to give no divisor
      for (skd=5;skd>1;skd--)
         if (fmod(skip,skd)==0)
            goto L48;
      skd=skip;

L48: // plotting of axis segment
      plu(zmin,0);                // goto Left side of axis
      strpos=ROUND(zmin/d-.5001); // starting ordinate must lie just to the left of zmin
      sk=fmod(strpos,skip);
      if (sk<0)
         sk+=skip;		  // scale mark count (from 1 to skip) start
      strpos*=d; 		  // start for numbers below axis; just left of axis

      for (;;) {                  // start of loop which plots axis segments
         strpos +=d;
         if (strpos>zmax+d/10000)
            break; 		  // +d/10000 to avoid falling just outside axis
         pld(strpos,0);      	  // plot of axis segment
         sk++;                    // scale mark count updated
         r=(fmod(sk,skd)==0 || zlog>0) ? long_tick : short_tick;
         pld(strpos,r);      	  // plot of scale mark
         plu(strpos,r*1.3);       // a little white in between
         if (sk==skip && skip!=10001) {      // plotting of numbers near axis
            sk=0;                  // reset scale mark count
            z=strpos*rverse;
            if (fabs(z)<zero)
               z=0;
            plformat((square)?-zin/2.:0,(square)?0:zin*.5,
                     "%.*g",P_precision,zlog?pow(10,z):z);
            if (fl && strpos+d*skip*.9999>zmax) {
               if (square)
                  plformat(-zin/2.,-2,"x10^%.*g^",P_precision,fl);
               else {
                  plu(strpos,r);
                  plformat(zin/2.,-1,"%.*g",P_precision,fl);
               }
            }
            if (gr && strpos!=P_xorig) {               // plotting of grid line
               P_yangle=aang;
               P_set();
               p=fabs(alen)*P_ppmm/(amax-amin);
               // reduce color intensity to 25%
               plcolor(1-(1-P_red)/4, 1-(1-P_green)/4, 1-(1-P_blue)/4);
               plu(strpos,(amax-aorig)*p);
               pld(strpos,(amin-aorig)*p);
               P_yangle=zang+90;
               P_set();
               plcolor(1-(1-P_red)*4, 1-(1-P_green)*4, 1-(1-P_blue)*4);
            }
         }
         plu(strpos,0);     // go back to axis

         if (zlog && d==1) {     // logarithmic division of axis-segments
            for (q=2;q<10;q++) {
               p=strpos+log10(q);
               if (p>zmax)
                  break;
               pld(p,0);
               r=(q==5) ? long_tick : short_tick;
               pld(p,r);
               pld(p,0);
            }
         }
      }

      pld(zmax,0);

      if (isix) {
         plotrm(0,plget(HEIGHT)*8./3.*zin,UP);
         plformat(-.5,zin*.5,text);      // plot of xtext
      } else {
         plotrm(0,plget(HEIGHT),UP);
         plformat(zin*.5,.5,text);    // plot of ytext
      }
   }
   P_sx=ssx;
}

// __________ P_log __________
// determines P_xorig or P_yorig
// logaritmizes axis data (zmi, zma, zorig) if log axis (zlog!=0)

void P_log(int *zlog,
           float *zmi,
           float *zma,
           float zlen,
           float *zorig,
           float zcross) {
   extern int P_cross;

   if (*zmi==*zma || zlen==0)
      return;

   *zorig=(P_cross) ? zcross : *zmi;
   if (*zlog==0)
      return;

   *zlog=1;                          // may be zlog was -1
   if (*zmi>*zma || *zmi<=0)
      P_err(1,""); // illegal min or max for log axis
   *zmi=log10(*zmi);
   *zma=log10(*zma);

   *zorig=(*zorig==0) ? *zmi : log10(*zorig); // if origin is illegal
}

// __________ plaxes __________

void plaxes(float xleft,
            float ybot,
            float xright,
            float ytop,
            float xlen,
            float ylen,
            char *xtext,
            char *ytext,
            char *text) {
   extern int P_xin,P_xlog,P_ylog,P_xgrid,P_xsquar,P_yin,P_ysquar,P_ygrid,
      P_xskip,P_yskip;
   extern float P_angle,P_sx,P_sy,P_xangle,P_xcross,P_xorig,P_yangle,P_ycross,
      P_yorig,P_xmark,P_ymark;
   float anglo,so,syo,xlft,xrght,xanglo,xorigo,ybt,ytp,yanglo,yorigo;
   int xlogo,ylogo;

   xlft=xleft;
   xrght=xright;
   ybt=ybot;
   ytp=ytop;

   P_log(&P_xlog,&xlft,&xrght,xlen,&P_xorig,P_xcross); // sets P_xorig and logaritmizes axis data if log.axis.
   P_log(&P_ylog,&ybt,&ytp,ylen,&P_yorig,P_ycross);

   // saving of values since both x- and y-axes are plotted as x-axes
   // with P_yorig=0, P_sy=1, and P_yangle=P_xangle+90

   xorigo=P_xorig;
   yorigo=P_yorig;
   P_yorig=0;
   xanglo=P_xangle;
   yanglo=P_yangle;
   anglo=P_angle;
   xlogo=P_xlog;
   ylogo=P_ylog;
   P_xlog=P_ylog=0;
   syo=P_sy;

   // for now, we plot in GXcopy mode. It should be the mode set by the user,
   // but then, we need to plot all lines (rectangle+ticks) in one stroke;
   // otherwise the ticks would erase their widths in the rectangle

   P_ax(xlft,xrght,xlen,xanglo,P_xmark,P_xskip,ybt,ytp,yorigo,ylen,yanglo,
        P_xin,P_xsquar,P_xgrid,xlogo,xtext,TRUE);       // plots x-axis

   so=P_sx;                 // saves scale P_factor of x-axis
   P_sx=syo;                // in case y-axes will not be redefined
   P_xorig=yorigo;

   P_ax(ybt,ytp,ylen,yanglo,P_ymark,P_yskip,xlft,xrght,xorigo,xlen,xanglo,
        P_yin,P_ysquar,P_ygrid,ylogo,ytext,FALSE);       // plots y-axis

   // partial restoration of values
   P_xorig=xorigo;
   P_yorig=yorigo;
   P_sy=P_sx;
   P_sx=so;
   P_xangle=xanglo;
   P_yangle=yanglo;
   P_set();

   // plotting text at bottom left of figure
   P_angle=ROUND(P_xangle/90)*90;
   P_set();
   plu(xleft,ybot);
   plotrm(0,plget(HEIGHT)*8./3.*P_xin,UP);
   plformat(.5,.5*P_xin,text);
   plum(0,0); // leave with pen in (xmin,ymin);

   // restoration of rest of values
   P_xlog=xlogo;
   P_ylog=ylogo;
   P_angle=anglo;
   P_set();
}

// $Id$
