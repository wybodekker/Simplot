#include <simpltsy.h>
#include <stdlib.h>
// __________ plshade __________

void plshade(float *xvert,
             float *yvert,
             int nvert,
             float dir,
             float wmesh,
             int ic) {
   extern float P_ppmm,P_xangle;
   struct vertex {
      float x,y,sine,cosi,dorg;
   };
   struct vertex *v;

   // for each vertex the following data are stored in v:
   // x,y: coordinates in plits (by P_dp, see above);
   // sine,cosi: sine and cosi of direction of line to next vertex (see below)
   // dorg: distance of this edge to the origin.
   // The first vertex is copied into the last (MXVERT+1) element

   // the equation of a polygon edge is: y*cos(b) = x*sin(b)-dorg
   // the equation of a shading line is: y*cos(a) = x*sin(a)-d*n
   // n = int; d = distance between lines
   // the coordinates of the intersection are:
   // x = (dorg*cos(a)-d*n*cos(b))/(cos(a)*sin(b)-sin(a)*cos(b))
   // y = (dorg*sin(a)-d*n*sin(b))/(cos(a)*sin(b)-sin(a)*cos(b))

   float a,botn,cosa,cosb,d,dn,denom,dorg,dx,dy,hyp,p,sina,sinb,x,y,z;
   int *indar,i,iindar,iv,down;

   if (nvert<3)
      return;
   v=(struct vertex *)malloc((nvert+1)*sizeof(*v));
   indar=(int *)malloc(nvert*sizeof(int));
   if (!indar)
      P_err(24,P_nu2str(nvert));

   d = MAX(wmesh*P_ppmm,P_ppmm/10);
   a = (P_xangle+dir)*Deg2Rad;            // absolute shading direction in radians
   sina = sin(a);
   cosa = cos(a);
   for (i=0;i<nvert;i++) {
      indar[i] = i;
      P_dp(xvert[i],yvert[i],&v[i].x,&v[i].y);
   }
   v[nvert] = v[0];

   botn = 30000;                                 // for lowest value of /n/
   for (i=0;i<nvert;i++) {
      x = v[i].x;
      dx = v[i+1].x-x;
      y = v[i].y;
      dy = v[i+1].y-y;
      hyp = MAX(hypot(dx,dy),1);                  // MAX to avoid degeneration in case of coinciding vertices
      sinb = dy/hyp;
      v[i].sine = sinb;
      cosb = dx/hyp;
      v[i].cosi = cosb;
      v[i].dorg = x*sinb-y*cosb;                  // distance (dorg) of edge to origin
      botn = MIN(botn,(x*sina-y*cosa)/d);
   }
   a = (int)botn;
   if (botn<0 && a!=botn)
      a -= 1;
   dn = a*d;

   // determination of the 2 intersections of polygon edges with shading
   // lines (for x- and y-coordinate see above): the v indices referring
   // to the various edges are stored in indar, in such a way that (a)
   // the two first indices refer to intersecting edges (thus avoiding
   // search for intersection with all edges), and (b) these two indices
   // are exchanged after plot of each shading line (thus the start of
   // next line is close to end of previous line).

   down = FALSE;                         // pen up
L100:
   dn += d;                              // distance to origin of next shading line
   iindar = -1;

   // selection of next edge
L120:
   iindar++;
   if (iindar>=nvert)            // no more intersections found
   { free(indar);
      free(v);
      return;
   }
   iv = indar[iindar];           // index of v array
   sinb = v[iv].sine;
   cosb = v[iv].cosi;
   dorg = v[iv].dorg;
   denom = cosa*sinb-sina*cosb;
   if (denom==0)
      goto L120;              // shading line and edge are parallel, so never intersect.
   x = (dorg*cosa-dn*cosb)/denom;
   y = (dorg*sina-dn*sinb)/denom;
   // may be intersection is on extension of edge

   if (fabs(sinb)>=.9)           // y-coordinate better suited than x-coordinate
   { p = y;
      a = v[iv].y;
      z = v[iv+1].y;
   } else {
      p = x;
      a = v[iv].x;
      z = v[iv+1].x;
   }
   if (p<MIN(a,z)-.001 || p>MAX(a,z)+.001)
      goto L120;    // intersection lies on extension of edge.

   if (down)
      P_p(x,y,ic);
   else
      P_p(x,y,UP);
   down = !down;
   if (down)
      goto L120;

   // exchange of intersection indices is realized by putting the index
   // in front of the array indar, and moving up the others.
   for (i=iindar;i>0;i--)
      indar[i] = indar[i-1];
   indar[0] = iv;
   goto L100;
}

// $Id$
