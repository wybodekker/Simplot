#ifdef msdos
#include <dos.h>
void P_mous(int *a,int *b,int *c,int *d) // execute mouse functions
{ union REGS to,from;
   to.x.ax = *a;
   to.x.bx = *b;
   to.x.cx = *c;
   to.x.dx = *d;
   int86(0x33,&to,&from);
   *a = from.x.ax;
   *b = from.x.bx;
   *c = from.x.cx;
   *d = from.x.dx;
}

void P_moush(void)	// hide mouse
{ int a=2,b,c,d;
   P_mous(&a,&b,&c,&d);
}

void P_mouss(void)	//  P_mouss - show mouse
{ int a=1,b,c,d;
   P_mous(&a,&b,&c,&d);
}

void P_mousi(void)	// initialize mouse
{ int a=0,b,c,d;
   P_mous(&a,&b,&c,&d);
   if (a>=0)
      return;
   a=4;
   c=getmaxx()/2;
   d=getmaxy()/2;
   P_mous(&a,&b,&c,&d); // move mouse to center
   P_mouss();
}
#else
void P_mous(void) {
   // just to have file "objects containing P_mous.o for msdos
}
#endif

// $Id$
