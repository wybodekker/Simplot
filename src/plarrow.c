// __________ plarrow __________

#include <simpltsy.h>
#include <string.h>
void plarrow(float dx,
            float dy,
            float dptr,
            float angs,
            float angl,
            int dubbel,
            int open,
            int filled,
            int perp,
            char *text)
{ extern float P_angle,P_ppmm,P_pndia,P_sx,P_sy,P_symhig,P_xorig,P_yorig;
  float al,arrl,as,dp,gap,tal,tas;
  int i,n;
  float x[5],y[5],da;

  if (P_ppmm==0) P_err(11,"");
  dp=(dptr==0.) ? P_symhig : dptr*P_ppmm; // pointer length in plits:
  as=(angs==0.) ? 30 : angs;                // small P_angle
  al=(angl==0.) ? 30 : angl;                // large P_angle
  if (as>al) P_err(26,"");
  arrl=hypot(dx*P_sx,dy*P_sy);              // find arrow length in plits:

  plotr(0,0,DOWN); // Why!? (needed if plarrow follows plinit immediately)
  plsave();
  plmvorg(plget(XPEN),plget(YPEN));         // mv origin to current position
  plot(0,0,UP);
  if (fabs(dx)<MINFLOAT) dx=0;
  if (fabs(dy)<MINFLOAT) dy=0;
  da=(dx==0 ? dy>0 ? 90
                   : -90
            : ((dx>0)==(P_sx>0) ? 0
                            : 180)+atan(dy/dx)/Deg2Rad);
  plrotate(da);   // rotate axes to put arrow on x-axis with start in origin
  P_sx=1; P_sy=1; // user units --> plits
  P_xorig=0; P_yorig=0;
  tas=tan(as*Deg2Rad);
  tal=tan(al*Deg2Rad);
  x[0]=dp;                    y[0]=-dp*tas;
  x[1]=0;                     y[1]=0;
  x[2]=dp;                    y[2]=dp*tas;
  x[3]=dp*(1-tas/tal);        y[3]=0;
  x[4]=x[0];                  y[4]=y[0];
  n=5;
  if (open) n=3;
  if (dubbel)
  { plpline(x,y,n,"",DOWN);
    if (filled) plshade(x,y,4,0,P_pndia/P_ppmm*.95,DOWN);
  }
  for (i=0;i<5;i++) x[i]=arrl-x[i];
  plpline(x,y,n,"",DOWN);
  if (filled) plshade(x,y,4,0,P_pndia/P_ppmm*.95,DOWN);

  gap=strlen(text) ? perp ? P_symhig*1.5
                          : plsize(text)*P_ppmm+P_symhig/2
		   : 0;
  plot(0,0,UP);
  plot((arrl-gap)/2,0,DOWN);
  plot((arrl+gap)/2,0,UP);
  plot(arrl,0,DOWN);
  plot(arrl/2,0,UP);
  if (perp) { P_angle=P_angle-90; P_set(); }
  plformat(0,0,text);
  plot(0,0,UP); // should not be necessary!? Did I not save enough variables?
                // without this, next move becomes draw (pen down instead of up)
  plunsave();
}

// $Id$
