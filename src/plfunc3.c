#include <simpltsy.h>
// __________ plfunc3 ____________

void plfunc3(float (*func)(float xf,float yf),
             float xmin,
             float ymin,
             float zmin,
             float xmax,
             float ymax,
             float zmax,
             float xcentr,
             float ycentr,
             float zcentr,
             float scale,
             float delta) {
   int i,im,inc,ip,ipen,ix=0,j,jy=0,nnx,nny,nt,nx,ny,ic,id,imax,imin,iv,iy;
   float delt,fxx,fxy,fyx,fyy,fyz,r,rmin,x,xinc,y,yinc,z,bu,dv,
   xl=0,xo,yl=0,ymnl=0,ymxl=0,yo;

#define LENBUF          3000
#define xproj(x,y)      (fxx*(x-xcentr)+fxy*(y-ycentr))
#define yproj(x,y,z)    (fyx*(x-xcentr)+fyy*(y-ycentr)+fyz*(z-zcentr))

   float xx[2],yy[2],buff[LENBUF];
   static int jxj[]={0,1,1,0,0,0,0,0,0,1,1,1,1,1,1,0};
   static int jyj[]={0,0,1,1,0,0,1,1,1,1,1,1,0,0,0,0};
   static int jzj[]={0,0,0,0,0,1,1,0,1,1,0,1,1,0,1,1};

   // computation of coefficients, scale P_factor and start point

   fxy=(xmin+xmax)/2-xcentr;
   fxx=(ymin+ymax)/2-ycentr;
   fyy=(zmin+zmax)/2-zcentr;
   r=sqrt(fxy*fxy+fxx*fxx+fyy*fyy);
   fxy *= (scale/r);
   fxx *= (scale/r);
   fyy /= r;
   fyz=sqrt(1.-fyy*fyy);
   fxx /= fyz;
   fxy /= -fyz;
   fyx=fxy*fyy;
   fyy *= -fxx;
   fyz *= scale;

   xx[0]=xmin;
   xx[1]=xmax;
   yy[0]=ymin;
   yy[1]=ymax;

   delt=delta;
   if (delt<0) {
      delt= -delt;

      // plot frame

      ipen=UP;
      for (i=0;i<16;i++) {
         x=(1-jxj[i])*xmin+jxj[i]*xmax;
         y=(1-jyj[i])*ymin+jyj[i]*ymax;
         z=(1-jzj[i])*zmin+jzj[i]*zmax;
         plotm(xproj(x,y),yproj(x,y,z),ipen);
         if (!i)
            plformat(0,0,"*");
         ipen=DOWN;
      }
   }
   rmin=MAXFLOAT;
   for (i=0;i<2;i++)
      for (j=0;j<2;j++) {
         r=hypot(xx[i]-xcentr,yy[j]-ycentr);
         if (r<rmin) {
            rmin=r;
            ix=i;
            jy=j;
         }
      }

   r=xproj(0.,0.);
   x=xx[ix];
   y=yy[jy];
   xinc=delt/(xproj(1.,0.)-r);
   i=1-ix;
   nx=(int)((xx[i]-x)/xinc-.5);         // rounded arithm
   if (nx<0) {
      nx= -nx-1;
      xinc= -xinc;
   }
   yinc=delt/(xproj(0.,1.)-r);
   i=1-jy;
   ny=(int)((yy[i]-y)/yinc-.5);
   if (ny<0) {
      ny= -ny-1;
      yinc= -yinc;
   }
   nt=MIN(nx,ny)*2;
   if (nt>LENBUF/3)
      P_err(0,""); // figure too large or grid too dense

   // generation of semi-perspective view

   ip= -1;
   nnx=0;
   nny=0;
   im=0;
   inc=0;
   iv=1;
   id=1;
   ic=1;
   ipen=UP;

L100:
   iy=inc-(inc/nt)*nt;
   if (iy<0)
      iy += nt;
   imin=iy+nt;
   imax=imin+nt;
   if (ip<inc) {
      ip=inc;
      goto L150;
   }

   if (inc<im)
      goto L120;
   if (ic==1)
      goto L200;
   goto L210;

L120:
   im=inc;
L150:
   z=func(x,y);
   bu=yproj(x,y,z);
   buff[imin]=bu;
   buff[iy]=bu;
   buff[imax]=bu;
   goto L210;
L200:
   z=func(x,y);
   buff[iy]=yproj(x,y,z);
L210:
   xo=xproj(x,y);
   yo=buff[iy];
   switch (iv) {
      case 1:
         if (yo>=buff[imax])
            goto L450;
         goto L300;
      case 2:
         goto L230;
      case 3:
         if (yo<=buff[imin])
            goto L450;
         goto L350;
   }

L230:
   if (yo>buff[imax])
      goto L300;
   if (yo<buff[imin])
      goto L350;
   goto L450;
L300:
   iv=3-iv;
   dv=1./(buff[imax]-yo-ymxl+yl);
   dv *= (yo-buff[imax]);
   goto L400;
L350:
   iv=5-iv;
   dv=1./(buff[imin]-yo-ymnl+yl);
   dv *= (yo-buff[imin]);
L400:
   plotm(xo+(xo-xl)*dv,yo+(yo-yl)*dv,ipen);
   ipen=UP+DOWN-ipen;
   if (iv==2)
      goto L230;
L450:
   plotm(xo,yo,ipen);
   xl=xo;
   yl=yo;
   ymnl=buff[imin];
   ymxl=buff[imax];
   if (yo>buff[imax])
      buff[imax]=yo;
   if (yo<buff[imin])
      buff[imin]=yo;
   switch (id) {
      case 1:
         ipen=DOWN;
      case 2:
         if (nnx==nx)
            return;
         nnx++;
         x += xinc;
         ic=1;
         inc++;
         id=(nny==0||nnx==nx)?4:3;
         goto L100;
      case 3:
         nny--;
         y -= yinc;
         ic=2;
         id=2;
         inc++;
         goto L100;
      case 4:
         if (nny==ny)
            return;
         nny++;
         y += yinc;
         ic=1;
         inc--;
         id=(nnx==0 || nny==ny)?2:5;
         goto L100;
      case 5:
         nnx--;
         x -= xinc;
         ic=DOWN;
         id=4;
         inc--;
         goto L100;
   }
}


// $Id$
