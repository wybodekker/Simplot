#include <simpltsy.h>
// plcont.f -- translated by f2c (version of 23 April 1993  18:34:30).
// You must link the resulting object file with the libraries:
//	-lf2c -lm   (in that order)

void P_cnt(float *z, int *n, int *m, int*error) {
   int i1;
   static int i;
   static float d1, d2;

   // checks size and content of array z(*).
   // Parameter adjustments
   --z;

   // Function Body
   *m = *n;
   if (*m <= 1) {
      *m = 2;
      P_err(4,"");
      goto L310;
   }
   d1 = z[2] - z[1];
   i1 = *m;
   for (i = 2; i <= i1; ++i) {
      d2 = z[i] - z[i - 1];
      if (d2 == 0) {
         goto L300;
      }
      if ((d2 < 0) != (d1 < 0)) {
         goto L300;
      }
      // L200:
   }
   return;
L300:
   P_err(6,"");
L310:
   *error = TRUE;
} // P_cnt

void plcont(float *xy, float *x, float *y, int *nx, int *ny, int *nxa, float *height, char *ident, int *dash) {
   // Initialized data

   static int itabl[40] = { 31,21,1,31,0,0,0,1,-1,0,21,31,11,21,1,1,0,1,
                            1,0,1,11,21,1,0,1,1,1,0,1,11,1,31,11,0,1,0,0,0,-1 };

   // System generated locals
   int xy_dim1, xy_offset, i1, i2, i3;

   // Local variables
   static int flag[1000];
   static float frac;
   static int nseg;
   static int i, achar, bchar, cchar, dchar, chold, chnew;
   static int ipoin;
   static int error, start;
   static float dj, dk;
   static int ix, iy, jx, lx, ly, my, kx, jy, ky;
   static float xn, yn;
   static int finish;
   static int kindex, iindex, jindex;
   static int nverse, mxa, ipn;
   static float xno, yno;

   // draws contour line through matrix /xy(nxa,ny)/ at height /height/.
   // coordinates of the matrix are in /x(nxa),y(ny)/.
   // they need not be equidistant, but should ascend or descend.
   // ident contains a string to be plotted somewhere in the contour line.

   // /dash/ contains layout of dashed line (0, if line to be drawn).
   // /flag(nxa*ny)/ is a scratch character array.
   // written by l.c. willemsens, iwis-tno, the hague, december 1983.
   // met malloc declareren als char[nxa*ny]:
   // Parameter adjustments
   --y;
   --x;
   xy_dim1 = *nx;
   xy_offset = xy_dim1 + 1;
   xy -= xy_offset;

   // Function Body
   //     data for cell edges (l=left, r=right, t=top,b=bottom)
   // -------------------------------------------------------------------
   //     indices for               relative coordinates of cell vertices
   //     /itable/ to               -------------------------------------
   //     find next edge             of current edge       of left bottom
   //                                                        of next cell
   // -------------------------------------------------------------------
   // defines van maken:
   achar = 1;
   bchar = 2;
   cchar = 3;
   dchar = 4;
   error = FALSE;
   P_cnt(&x[1], nxa, &mxa, &error);
   P_cnt(&y[1], ny, &my, &error);
   if (error) {
      return;
   }
   if (mxa > *nx) {
      mxa = MAX(*nx,2);
      P_err(4,"");
      return;
   }
   i1 = mxa * my;
   for (i = 1; i <= i1; ++i) {
      flag[i - 1] = achar;
      // L140:
   }
   i1 = my - 1;
   for (ly = 0; ly <= i1; ++ly) {
      ipoin = 13;
      // (start index for /itabl/ to look for intersection of
      // contour with left edge of left-most matrix cell)
      i2 = mxa - 1;
      for (lx = 0; lx <= i2; ++lx) {
         nverse = 0;
         kindex = 0;
         // (unique number for starting edge)
         nseg = 0;
L150:
         ix = lx;
         iy = ly + nverse;
         start = TRUE;
         finish = FALSE;
L180:
         i3 = ipoin + 2;
         for (ipn = ipoin; ipn <= i3; ++ipn) {
            // if contour intersects cell edge(indices jx,jy,kx,ky),
            // draw line to point of intersection.
            ipoin = itabl[ipn + nverse - 1];
            jx = itabl[ipoin + 3] + ix;
            if (jx <= 0 || jx > mxa) {
               goto L450;
            }
            kx = itabl[ipoin + 4] + ix;
            if (kx <= 0 || kx > mxa) {
               goto L450;
            }
            jy = itabl[ipoin + 5] + iy;
            if (jy <= 0 || jy > my) {
               goto L450;
            }
            ky = itabl[ipoin + 6] + iy;
            if (ky <= 0 || ky > my) {
               goto L450;
            }
            dj = xy[jx + jy * xy_dim1] - *height;
            dk = xy[kx + ky * xy_dim1] - *height;
            // (height differences of cell vertices with contour)
            if ((dj < 0) == (dk < 0)) {
               goto L450;
            }
            frac = dj / (dj - dk);
            xn = x[jx];
            yn = y[jy];
            iindex = (jy - 1) * mxa + jx;
            jindex = (iindex << 1) + jx - kx;
            //                 (unique number for cell edge)
            if (jy == ky) {
               // intersection of contour with horizontal matrix line
               xn += frac * (x[kx] - xn);
               // (exact x-coordinate of point of intersection)
               chold = bchar;
               chnew = cchar;
            } else {
               //                 intersection with vertical line
               yn += frac * (y[ky] - yn);
               chold = cchar;
               chnew = bchar;
            }
            if (flag[iindex - 1] == achar) {
               flag[iindex - 1] = chold;
            } else if (flag[iindex - 1] == chnew) {
               flag[iindex - 1] = dchar;
            } else {
               // intersection already earlier found;
               // accepted only when returning to start.

               if (kindex != jindex) {
                  goto L450;
               }
               finish = ! start;
            }
            if (start) {
               start = FALSE;
               kindex = jindex;
               // (unique number for starting edge)
               plu( xn,  yn);
            } else {
               ++nseg;
               if (nseg == 4) {
                  plformat(0, 0, ident);
               }
               plot(xn, yn, dash);
               if (finish) {
                  goto L550;
               }
            }
            ix = itabl[ipoin + 7] + ix;
            iy = itabl[ipoin + 8] + iy;
            xno = xn;
            yno = yn;
            goto L180;
L450:
            if (start) {
               goto L550;
            }
            // (the 1st hit only the top edge is investiga ted.)
            // L500:
         }
         if (nverse == 0) {
            // contour ended on border of matrix.
            // now return to start of contour and draw the other part
            // of the contour in the opposite direction.
            nverse = 1;
            ipoin = 32;
            goto L150;
         }
L550:
         ipoin = 23;
         // (start index for /itabl/ to look for intersection of
         // contour with top edge)
         // L600:
      }
      // L700:
   }
} // plcont

// $Id$
