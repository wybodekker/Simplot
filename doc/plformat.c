#include <stdio.h>
#include <string.h>
#include <simplot.h>
int main()
{ int i,j,k,nf=7,ifont;
  float x,y;
  char *font[]={"H","S","A","AB","T","ZCMI","ZD"};
  char *fontname[]={"Helvetica",
                    "Symbol",
		    "Artist",
		    "Artist-Bold",
		    "Triplex",
                    "ZapfChancery-MediumItalic",
                    "ZapfDingbats"};

  for (ifont=0;ifont<nf;ifont++)
  { plinit(PS,font[ifont],A4,25,269,"C",font[ifont]);
    plset(HEIGHT,5);

    plfont();   // switch to alt font
    plformat(.5,.5,"%s - %s",font[ifont],fontname[ifont]);
    plfont();   // back to normal font
    plmvorgm(0,-15);
  
    plset(HEIGHT,3);
    for (i=32;i<128;i+=32)
    { x=(i-32)*1.7;
      for (j=0;j<32;j++)
      { y=-j*6;
        k=i+j;
        plu(x,y);
        if (strchr("@^_#",k))   // these chars must be doubled 
             plformat(.5,.5,"%3d (%c%c)@   %c%c  # %c%c",k,k,k,k,k,k,k);
        else plformat(.5,.5,"%3d (%c)@   %c  # %c",k,k,k,k);
                // # must be followed by space, else we get # instead of shifted # 
      }
    }
    plframe(5,3);
    plmvorgm(-25,-254);
    plend();
  }
  exit(0);
}


// $Id$
