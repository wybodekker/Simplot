//  __________ pltrace3 __________
// plotting functions with pltrace
// each curve is placed in a separate square frame
// features: distribution of plots over the plot-page with plreserv
//           use of plframe and plclip

float a,b,asq,bsq;
#include <values.h>
#include <string.h>
#include <simplot.h>
#include <math.h>
#define S(x) ((x)*(x))

float snail (float x,float y) {
   return S(x*x+y*y-a*x)-bsq*(x*x+y*y);
}
float cassin(float x,float y) {
   return S(x*x+y*y+asq)-4*asq*x*x-bsq*bsq;
}
float folium(float x,float y) {
   return x*x*x+y*y*y-3*a*x*y;
}
float astrid(float x,float y) {
   return pow((x*x),.333333)+pow((y*y),.333333)-pow((a*a),.333333);
}
float concho(float x,float y) {
   return S(y-a) * (x*x+y*y)-bsq*y*y;
}
float sinus (float x,float y) {
   return y-a*sin(b*x);
}

void curve(float (*func)(float,float),float p,float q,char *name,char *form) {
   a=p;
   b=q;
   asq=a*a;
   bsq=b*b;
   plframe(-1,0);
   plreserv(55,50,85);
   plu(0,0);
   pld(0,0);
   plframe(30,2);           //box around origin
   plu(0,-35);
   plformat(0,-.5,"%s\n%s\na=%g b=%g",name,form,a,b);
   pltrace(func,-30,-30,30,30,0,3," ",DOWN);
}

int main() {
   plinit(PS,"pltrace3",A4,0,0,"","");
   plclip(0,20,185,277);

   // plot several frames (r*r cm) and a curve in it

   curve(snail ,20,10  ,"snail-line",            "(x^2^+y^2^-ax)^2^=b^2^(x^2^+y^2^)");
   curve(cassin,20,19  ,"cassini's ovals",       "(x^2^+y^2^+a^2^)^2^=4a^2^x^2^+b^4^");
   curve(cassin,20,20  ,"bernoulli's lemniscate","(x^2^+y^2^)^2^=a^2^(x^2^-y^2^)");
   curve(folium,10, 0  ,"descartes' folium",     "x^3^+y^3^=3axy");
   curve(astrid,30, 0  ,"astroid",               "x^2/3^+y^2/3^=a^2/3^");
   curve(concho,10,20  ,"nicomedes' conchoid",   "(y-a)^2^(x^2^+y^2^)=b^2^y^2^");
   exit(0);
}
// $Id$
