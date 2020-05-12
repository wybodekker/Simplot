// simplter - print simplot error message

#include <simpltsy.h>
#define OUT(a,b,c) fprintf(stderr,"Simplot error in "a": "b" \n",c); break;
int main(int argc, char *argv[]) {
   char *s=argc>2?argv[2]:"";
   switch(atoi(argv[1])) {
      case  0:
         OUT("plfunc3",	"figure too large or grid too dense%s",s)
      case  1:
         OUT("plaxes",	"illegal min or max for log axis%s",s)
      case  2:
         OUT("separs",	"discontinuous increase of bar separations%s",s)
      case  3:
         OUT("plcfit",	"<3 non-equiv. points%s",s)
      case  4:
         OUT("plcont",	"nxa must not exceed nx%s",s)
      case  5:
         OUT("plcont",	"nxa or ny must be > 1%s",s)
      case  6:
         OUT("plcont",	"values in x- and y-arrays must ascend or descend%s",s)
      case  7:
         OUT("P_p",		"illegal value for line style (should be UP or DOWN)%s",s)
      case  8:
         OUT("pltrace",	"out of space for saving %s points",s)
      case  9:
         OUT("pleyem",	"eye too close to focus%s",s)
      case 10:
         OUT("plclip",	"viewport error%s",s)
      case 11:
         OUT("simplot",	"plinit never called%s",s)
      case 12:
         OUT("plinit",	"illegal value (%s) for driver",s)
      case 13:
         OUT("plformat",	"format generates > %s chars",s)
      case 14:
         OUT("plget",		"predefined name unknown%s",s)
      case 15:
         OUT("plinit",	"stack allocation failure%s",s)
      case 16:
         OUT("plhis[t]",	"illegal histogram type (not BARS, STICKS or ENVELOPE)%s",s)
      case 17:
         OUT("plset",		"unknown type%s",s)
      case 19:
         OUT("interpreter",	"unknown paper size%s",s)
      case 20:
         OUT("plotm3",	"eye-position not set%s",s)
      case 21:
         OUT("plpolf",	"k not 0-%s",s)
      case 22:
         OUT("plpolf",	"k (%s) >=n",s)
      case 23:
         OUT("plsave",	"stack full%s",s)
      case 24:
         OUT("plshade",	"number of vertices (%s) too large for available memory",s)
      case 25:
         OUT("plhiss",	"x-array not ascending%s",s)
      case 26:
         OUT("plarrow",       "small angle larger than large angle%s",s);
      case 27:
         OUT("plsmooth",	"smoothing range (%s) even or outrange",s)
      case 28:
         OUT("plunsave",	"stack underflow%s",s)
      case 29:
         OUT("interpreter",	"syntax error%s",s)
      case 30:
         OUT("interpreter",	"unbalanced parentheses%s",s)
      case 31:
         OUT("interpreter",	"no expression present%s",s)
      case 32:
         OUT("interpreter",	"more than %s variables",s)
      case 33:
         OUT("interpreter",	"name too long%s",s)
      case 34:
         OUT("interpreter",	"input file not found%s",s)
      case 35:
         OUT("interpreter",	"predefined name not found%s",s)
      case 36:
         OUT("interpreter",	"could not find alternate file %s",s)
      case 37:
         OUT("interpreter",	"too many (%s) parameters for plformat",s)
      case 38:
         OUT("interpreter",	"unknown routine %s",s)
      case 39:
         OUT("interpreter",	"array bound error - use less than %s elements",s)
      case 40:
         OUT("interpreter",	"plformat (%s) may not use s-format. put strings in the formatstring",s)
      case 41:
         OUT("plsmooth",	"memory allocation error%s",s)
      case 42:
         OUT("plinit",	"problems loading X-font %s",s)
      case 43:
         OUT("plinit",	"cannot connect to X-server: this program needs X-windows%s",s)
      case 44:
         OUT("plinit",	"Window manager did not set icon sizes - using default%s",s)
      case 45:
         OUT("plinit",	"structure allocation for windowName failed%s",s)
      case 46:
         OUT("plinit",	"structure allocation for iconName failed%s",s)
      case 47:
         OUT("plinit",        "could not open plotfile (%s)",s)
      case 48:
         OUT("plinit",	"unknown font %s",s)
      case 49:
         OUT("plformat",      "string too large %s",s)
      case 50:
         OUT("plinit",        "X11 output currently does not work, due to incompatibility of XView with Xlib%s",s)
      default:
         OUT("simplot",	"unknown error %s",s)
   }
   exit(0);
}

