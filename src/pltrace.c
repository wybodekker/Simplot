#include <simpltsy.h>
#define MTRAC 10000      // maximum nr of saved points for pltrace
int		P_mtrac=MTRAC;
float		P_xtrac[MTRAC];
float		P_ytrac[MTRAC];
int		P_itrac;
float		P_dtrac;
int		P_ntrac;
int		P_otrac;

void P_sav(float x,float y) // save intersections for pltrace
{ P_otrac = TRUE;
   for (P_itrac=0;P_itrac<P_ntrac;P_itrac++)
      if (fabs(P_xtrac[P_itrac]-x)<P_dtrac)
         if (fabs(P_ytrac[P_itrac]-y)<P_dtrac)
            return;
   P_otrac = FALSE;
   if (P_ntrac==P_mtrac)
      P_err(8,P_nu2str(P_ntrac));
   P_xtrac[P_ntrac] = x;
   P_ytrac[P_ntrac] = y;
   P_ntrac++;
}

// __________ pltrace __________

void pltrace( float (*f)(float,float),
              float xmin,
              float ymin,
              float xmax,
              float ymax,
              float resol,
              float grid,
              char *ident,
              int ic) {
   extern float P_sx,P_xpen,P_ppmm;
   extern float P_sy,P_ypen;
   static int ixdir[] = {1, 1, 0,-1,-1,-1, 0, 1};
   static int iydir[] = {0, 1, 1, 1, 0,-1,-1,-1};
   float h,xa,xb;
   float x,xx,xgrid,xstep,xlo,xhi;
   float y,yy,ygrid,ystep,ylo,yhi;
   float fnew,ffnew,fffnew,fold,ffold,fffold,ffmid,prfold;
   float            xxxnew,           xxxold,      prxold;
   float      yynew,yyynew,     yyold,yyyold,yymid,pryold;
   int n,closed,idir,ifirst=0,iturn,iturn0=0,ntrac0;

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

   if (P_ppmm==0)
      P_err(11,"");
   P_ntrac=ntrac0=P_otrac=P_itrac=0;
   P_dtrac = MAX(resol,.05)*P_ppmm;               // resolution in plits is at least .05 mm
   xstep = P_dtrac/P_sx;
   ystep = P_dtrac/P_sy;   // resolution in user units
   P_dtrac*=2;                 		        // points closer then P_dtrac plits are considered identical
   xgrid = grid/P_sx*P_ppmm;
   ygrid = grid/P_sy*P_ppmm;         		// grid-widths in user units

   P_ntrac = 0;

   for (x=xmin;x<=xmax;x+=xgrid) {
      fnew = f(x,ymin);
      for (y=ymin+ygrid;y<=ymax;y+=ygrid) {
         fold = fnew;
         fnew = f(x,y);
         if ((fnew>0) != (fold>0)) { // sign changed between two grid lines; approach to starting point of contour:
            yyold = y-ygrid;
            yynew = y;
            ffold = fold;
            ffnew = fnew;
            while (yynew-yyold>ystep) {
               yymid = (yynew+yyold)/2;
               ffmid = f(x,yymid);
               if ((ffmid>0) == (ffold>0)) {
                  ffold = ffmid;
                  yyold = yymid;
               } else {
                  ffnew = ffmid;
                  yynew = yymid;
               }
            }
            ntrac0 = P_ntrac; // first intersection to be saved;
            // remember it for plotting the ident
            closed = FALSE;

            // trace contour in +x-direction (iturn0=-1)
            // and in -x-direction (iturn0=1):
            for (iturn0=-1;iturn0<=1;iturn0+=2) {
               idir = 2;                             // direction for first step
               iturn = iturn0;                       // initial increment for idir
               xa = MAX(x-xgrid*(iturn+1)/2,xmin);
               xb = MIN(x-xgrid*(iturn-1)/2,xmax); // initial window
               xxxold = x;
               yyyold = yyold;
               fffold = ffold;

               xxxnew = x;
               yyynew = yynew;
               fffnew = ffnew;
               n = 0;        // nr of plotsteps done for this contour segment
               // used only for testing on closed contour

L30:
               xlo = xa-xstep/1000;
               ylo = ymin;
               xhi = xb+xstep/1000;
               yhi = ymax;
               // vertical column between grid lines
L40:
               h = fffold/(fffnew-fffold);
               xx = xxxold-(xxxnew-xxxold)*h;
               yy = yyyold-(yyynew-yyyold)*h;        // position of interpolated point
               if (n==0) {
                  plot(xx,yy,UP);
                  plot(xx,yy,DOWN); // bug: causes undesirable penup motions!
                  if (iturn0==-1) {
                     P_sav(P_xpen,P_ypen);
                     ifirst = P_itrac;                   // remember where starting point was saved
                     if (P_otrac)
                        goto L90;
                  }
               }
               plot(xx,yy,ic);
               n++;
               if (xx<xlo || xx>xhi || yy<ylo || yy>yhi) // window was left
                  { if (yy<ylo || yy>yhi)
                     goto L65;         // plotspace was left at top or bottom
                  P_sav(P_xpen,P_ypen); // save intersection with grid line
                  if (P_otrac) {
                     closed = TRUE;
                     goto L65;
                  }
                  if (xx<xlo) { // move window to the left:
                     n--;      // this step should not be counted
                     xb = xa;
                     xa -= xgrid;
                     if (xa<xmin-xstep)
                        goto L65;  // plotspace was left at the left
                  } else                          // move window to the right:
                  {
                     xa = xb;
                     xb = MIN(xb+xgrid,xmax);
                     if (xa==xb)
                        goto L65;         // plotspace was left at right
                  }
                  P_p(P_xpen,P_ypen,UP);           // move back into window
                  goto L30;                       // do plotstep again, within new window
               }

               prfold = fffold;
               prxold = xxxold;
               pryold = yyyold;

               fffold = fffnew;
               xxxold = xxxnew;
               yyyold = yyynew;

               idir = (idir+3*iturn+8)%8;
               xxxnew = xxxold+ixdir[idir]*xstep;
               yyynew = yyyold+iydir[idir]*ystep;
               fffnew = f(xxxnew,yyynew);
               iturn = -iturn;
               if ((fffnew>0) == (fffold>0)) { // step would not P_cross: replace P_otrac with previous P_otrac
                  fffold = prfold;
                  xxxold = prxold;
                  yyyold = pryold;
                  idir += (iturn+8);
                  if ((idir/2)*2!=idir)
                     idir += iturn;
                  idir %= 8;
                  iturn = -iturn;
               }
               goto L40;

L65:    // plot identification:
               if (*ident)
                  if (iturn0==-1) {
                     n = (P_ntrac+ntrac0)/2;
                     P_p(P_xtrac[n],P_ytrac[n],UP);   // plot at middle saved point
                     plformat(0,0,"%s",ident);
                     if (closed && (P_itrac==ifirst))
                        goto L90;
                  }
            }
         }
L90:
         ;
      }
   }
}


// $Id$
