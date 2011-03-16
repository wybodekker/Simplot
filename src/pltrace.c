#include <simpltsy.h>
#define MTRAC 10000      // maximum nr of saved points for trace
float		P_xtrac[MTRAC];
float		P_ytrac[MTRAC];
float		P_xdel,P_ydel;
int		P_ntrac;

// save intersections for pltrace
int P_sav(float x,float y) {
  int i;
  // return 1 if we're closing the contour
  for (i=0;i<P_ntrac;i++)
    if (fabs(P_xtrac[i]-x) < P_xdel && fabs(P_ytrac[i]-y) < P_ydel) return(1);
  // otherwise, save the new point and return 0:
  P_xtrac[P_ntrac] = x;
  P_ytrac[P_ntrac] = y;
  // test if room available:
  if (P_ntrac++ >= MTRAC) { printf("contour: too many intersections!"); exit(1); }
  return(0);
}

// __________ pltrace __________

void pltrace( char *ident,
             float (*func)(float,float),
             float xmin,
             float ymin,
             float xmax,
             float ymax,
             float steppercent,
             float gridpercent,
               int linetype) {
  extern float P_ppmm;
  static int ixdir[] = {1, 1, 0,-1,-1,-1, 0, 1};
  static int iydir[] = {0, 1, 1, 1, 0,-1,-1,-1};
  float h,xa,xb;
  float x,xx,xlo,xhi;
  float y,yy,ylo,yhi;
  float fnew,ffnew,fffnew,fold,ffold,fffold,ffmid,prfold;
  float            xxxnew,           xxxold,      prxold;
  float      yynew,yyynew,     yyold,yyyold,yymid,pryold;
  int n,idir,iturn,iturn0,n0=0;
  float xstep,ystep,xgrid,ygrid;

  /* define step-directions:


  	      2
  	  3   !   1
  	   \  !  /
  	    \ ! /
  	     \!/
  	 4----.----0
  	     /!\
  	    / ! \
  	   /  !  \
  	  5   !   7
  	      6
  */

  if (P_ppmm == 0) P_err(11,"");
  if (steppercent == 0) steppercent = 1;
  if (gridpercent == 0) gridpercent = 10;
  xstep = (xmax-xmin)*steppercent/100;
  ystep = (ymax-ymin)*steppercent/100;
  xgrid = (xmax-xmin)*gridpercent/100;
  ygrid = (ymax-ymin)*gridpercent/100;
  P_xdel = xstep+xstep;        // points closer then dtrac plits are considered identical
  P_ydel = ystep+ystep;        // points closer then dtrac plits are considered identical
  P_ntrac = 0;

  for (x=xmin;x<=xmax;x+=xgrid) {
    fnew = func(x,ymin);
    for (y=ymin+ygrid;y<=ymax;y+=ygrid) {
      fold = fnew;
      fnew = func(x,y);
      if ((fnew>0) != (fold>0)) { // sign changed between two grid lines; approach to starting point of contour:
        yyold = y-ygrid;
        yynew = y;
        ffold = fold;
        ffnew = fnew;
        while (yynew-yyold>ystep) {
          yymid = (yynew+yyold)/2;
          ffmid = func(x,yymid);
          if ((ffmid>0) == (ffold>0)) {
            ffold = ffmid;
            yyold = yymid;
          } else {
            ffnew = ffmid;
            yynew = yymid;
          }
        }

        // trace contour in +x-direction (iturn0=-1)
        // and in -x-direction (iturn0=1):
        for (iturn0=-1;iturn0<=1;iturn0+=2) {
          int ready = FALSE;
          idir = 2;                           // direction for first step
          iturn = iturn0;                     // initial increment for idir
          xa = MAX(x-xgrid*(iturn+1)/2.0,xmin); // otherwise, save the new point and return 0:2,xmin);
          xb = MIN(x-xgrid*(iturn-1)/2.0,xmax); // initial window
          xxxold = x;
          yyyold = yyold;
          fffold = ffold;

          xxxnew = x;
          yyynew = yynew;
          fffnew = ffnew;
          n = 0;        // nr of plotsteps done for this contour segment
                        // used only for testing on closed contour
          while (!ready) {
            xlo = xa-xstep/1000;
            ylo = ymin;
            xhi = xb+xstep/1000;
            yhi = ymax;
            // vertical column between grid lines
            h = fffold/(fffnew-fffold);
            xx = xxxold-(xxxnew-xxxold)*h;
            yy = yyyold-(yyynew-yyyold)*h;    // position of interpolated point
            if (n==0) {
              plot(xx,yy,UP);
              if ((iturn0 == -1) && P_sav(xx,yy)) {
                ready = TRUE;
                break;
              }
            }
            plot(xx,yy,linetype);
            n++;
            if (xx>xlo && xx<xhi && yy>ylo && yy<yhi) { // stays in window
              prfold = fffold;
              prxold = xxxold;
              pryold = yyyold;
             
              fffold = fffnew;
              xxxold = xxxnew;
              yyyold = yyynew;
             
              idir = (idir+3*iturn+8)%8;
              xxxnew = xxxold+ixdir[idir]*xstep;
              yyynew = yyyold+iydir[idir]*ystep;
              fffnew = func(xxxnew,yyynew);
              iturn = -iturn;
              if ((fffnew>0) == (fffold>0)) { // step would not cross: replace otrac with previous otrac
                 fffold = prfold;
                 xxxold = prxold;
                 yyyold = pryold;
                 idir += (iturn+8);
                 if ((idir/2)*2!=idir)
                    idir += iturn;
                 idir %= 8;
                 iturn = -iturn;
              }
            } else {
              if (yy<ylo || yy>yhi) break; // plotspace was left at top or bottom
              if (P_sav(xx,yy)) break;     // save intersection with grid line
              if (xx<xlo) {                // move window to the left:
                n--;                       // this step should not be counted
                xb = xa;
                xa -= xgrid;
                if (xa<xmin-xstep) break;  // plotspace was left at the left
              } else {                     // move window to the right:
                xa = xb;
                xb = MIN(xb+xgrid,xmax);
                if (xa==xb) break;         // plotspace was left at right
              }
            }
          }
          if (ready) break;
        } // for (iturn0...
        if (n) {
          int i;
          i = (P_ntrac+n0)/2;
          plot(P_xtrac[i],P_ytrac[i],UP);
          plformat(0,0,"%s",ident);
          n0 = P_ntrac;
        }
      } // if ((fnew>0)
    } // for (y= 
  } // for (x=
} // trace

// $Id$
