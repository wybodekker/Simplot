#include <simplot.h>
#include <stdio.h>
int main() {
   int i,Fmin=-22,Fmax=158,Cmin=-30,Cmax=70;

   plinit(PS,"",A4,50,50,"TB","");

   for (i=0;i<=66;i+=66) {
      plmvorgm(i,0);
      // note that we need tricks to put the Celsius and the Fahrenheit
      // on the correct side. Celsius is put above the Fahrenheit axis
      // and vice versa, and spaces are used for shifting

      plaxes(0,Fmin,0,Fmax,0,200,"","   #0#Celsius","");
      // plots vertical scale; x-axis not used
      plset(YIN,TRUE);
      // numbers will be plotted "inside", i.e. right of y-axis
      plmvorgm(2,0);
      // moves origin 2 mm to the right
      plaxes(0,Cmin,0,Cmax,0,200," ","#0#Fahrenheit   "," ");
      // plots celsius scale 2 mm right of fahrenheit scale
      plset(YIN,FALSE);
      // resets plotting 'outside' i.e. left of y-axis
      plset(YMARK,TRUE);
      // causes plotting of scale marks at each degree
   }
   plset(HEIGHT,5);
   plotm(-33,-10,UP);
   plformat(0,0,"Temperature scales");
   plframe(5,5);
   exit(0);
}
// $Id$
