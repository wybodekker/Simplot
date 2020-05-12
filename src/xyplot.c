// __________ xyplot __________
// reads a file containing graphic; see the manual page for more information

#include <string.h>
#include <simplot.h>
#include <stdlib.h>
#include <values.h>

#define PLLINE 0
#define PLHIST 1
#define WINMAX 500
#define MAXCOLORS 10	// up tho this many color markers
#define ZR  number=numpos=0;           return;
#define ZDR number=numpos=0; pldraw(); return;
#define DR                   pldraw(); return;

// this assumes sorted data!! Maybe we should make it empty
typedef char str8[8];
str8 *mrk;
int ncolor=0;
int ipol1,ipoln; // first point, nr of points for polynomial
char last;
str8 marker;
struct {
   char c;
   float red,green,blue;
}
mrkcol[MAXCOLORS];
char text[511]="";
char xtext[511]="";
char ytext[511]="";
char in_file[255]="/tmp/XXXXXX";// taken from command line or, by default, created with mkstemp
char out_file[255]="xyplot.txt";// in_file.txt or, if in_file was empty: xyplot.txt
char bin_file[255]="xyplot.out";// in_file.out or, if in_file was empty: xyplot.out
char plot_file[255]="";      	// in_file.eps or, if in_file was empty: xyplot (plinit will hang-on the .eps)
char plot_command[255]="lpr ";
char temp[511];
char numstring[100]="";
int mark=FALSE;
char *p;

typedef struct {
   char id[16];		// short identifier for the window
   float low,high;	// xrange of the window
   char ident[50];	// name of the window
}
xwindow;

xwindow win[WINMAX];
float *x,*y,xl=120,yl=120;
float hsym = 3;
float dx,dy; //origin position

float xmin_cur,ymin_cur,xmax_cur,ymax_cur,xmin,ymin,xmax,ymax,number=0;
float x1=MAXFLOAT,x2=MAXFLOAT;
int n=0,poldeg=0,conn=FALSE,nwin=0;
int stickmode=FALSE,grid=FALSE;
int even=FALSE,odd=FALSE;
int print_coef=FALSE;
int batch=FALSE;
int leftdigits = 0;
float dot=1;
double *polcoef;

void set_marker(int i) {
   int j;
   float xx = x[i];
   strcpy(marker,mrk[i]);
   // look if last char occurs in color table:
   last=marker[strlen(marker)-1];
   for (j=0; j<ncolor; j++)
      if (last==mrkcol[j].c) {
         plcolor(mrkcol[j].red,mrkcol[j].green,mrkcol[j].blue);
         marker[strlen(marker)-1]='\0';  // remove the last char
         break;
      }
   if (*marker) {
      plu(xx,y[i]);
      plformat(0,0,marker);
   } else {
      pldot(xx,y[i],dot);
   }
   plcolor(Black);
}

int setpoly(int i) {
   int j;
   if (i>=ipoln) {
      j = ipoln - 1;
      plmess("Polynomial degraded from %d to %d",i,j);
   } else {
      j = poldeg = i;
   }
   if ( j >50 ) {
      j = 50; // the maximum for simplot
      plmess("Polynomial degraded to %d (the maximum)\n",j);
   }
   polcoef=(double *)realloc(polcoef,(1+poldeg)*sizeof(double));
   return j;
}

void print_help(void) {
   printf(
      "-1          datafile contains y-values only, x set to i++\n"
      "-B          no X display, just make pdf and send it to plotter\n"
      "-b          no X display, just make pdf\n"
      "-c          set connect mode\n"
      "-d <n>      fit polynomial of degree n through the points\n"
      "-D <n>      set dot-diameter to n mm (default: 1)\n"
      "-e <n> <m>  initial expansion in the x direction\n"
      "-g          set grid on\n"
      "-h          print this help\n"
      "-H <n>      set symbol height\n"
      "-m          datafile contains extra column with markers\n"
      "-n <n>      maximum number of datapoints to read\n"
      "-o <n>      offset in bytes\n"
      "-p <string> plot file name (default: xyplot)\n"
      "-s          set stick mode\n"
      "-t <string> caption for the picture\n"
      "-w <n>      wordlength\n"
      "-X <n>      length of the x-axis in mm (default: 120)\n"
      "-x <string> text for the x-axis\n"
      "-Y <n>      length of the y-axis in mm (default: 120)\n"
      "-y <string> text for the y-axis\n"
      "\nsuffixes for counters:\n"
      "k 1024        K 1024*wordlength\n"
      "m 1024*1024   M 1024*1024*wordlength\n"
      "w wordlength\n"
   );
}

void extrema(void) {
   int i;
   for (xmin=xmax=*x,ymin=ymax=*y,i=1;i<n;i++) {
      if (x[i]<xmin)
         xmin=x[i];
      else if (x[i]>xmax)
         xmax=x[i];
      if (y[i]<ymin)
         ymin=y[i];
      else if (y[i]>ymax)
         ymax=y[i];
   }
   xmin_cur=xmin;
   xmax_cur=xmax;
   ymin_cur=ymin;
   ymax_cur=ymax;
}

void pldraw(void) {
   extern float xmin_cur,ymin_cur,xmax_cur,ymax_cur,*x,*y;
   extern int n,poldeg,conn;
   int i,poldeg_now,ifirst,idel;
   float s,ss,d,xx;
   void (*pl)(float x, float y);
   if (xmin_cur==xmax_cur||ymin_cur==ymax_cur) {
      xmin_cur=xmin;
      xmax_cur=xmax;
      ymin_cur=ymin;
      ymax_cur=ymax;
   }

   if (plget(PLOTTER) == X) {
      plpage();
      plset(HEIGHT,hsym); // plpage resets most vars
   }

   // light yellow background
   plfcolor(LightYellow);
   plset(RECTFILL,TRUE);
   plrectm(0,0,xl,yl);
   plset(RECTFILL,FALSE);
   // force room for leftdigits left of y-axis
   plcolor(White);
   plum(0,0);
   pldm(-(leftdigits+1)*plsize("0"),0);
   plcolor(Black);

   // axes
   plset(XGRID,grid);
   plset(YGRID,grid);
   plaxes(xmin_cur,ymin_cur,xmax_cur,ymax_cur,xl,yl,xtext,ytext,text);
   plclipm(0,0,xl,yl);

   // data
   ifirst=odd?1:0;
   idel=(even||odd)?2:1;
   if (stickmode) {
      for (i=ifirst,pl=plu;i<n;i+=idel) {
         xx=x[i];
         if (mark)
            set_marker(i);
         if (xx<xmin_cur)
            continue;
         if (xx>xmax_cur)
            break;
         plrect(xx,y[i],xx,0);
      }
      if (nwin)	// plot windows if any were defined
         { for (i=0;i<nwin;i++)
            if (win[i].high>xmin_cur && win[i].low<xmax_cur) {
               d=(ymax_cur-ymin_cur)/40;
               plrect(win[i].low,ymin_cur,win[i].high,ymin_cur+d);
               plu((win[i].high+win[i].low)/2,ymin_cur+d/2);
               plformat(0,0,"%s",win[i].id);
            }
      }
   } else {
      if (conn)
         for (i=ifirst,pl=plu;i<n;i+=idel) {
            xx=x[i];
            if (xx<xmin_cur)
               continue;
            pl(xx,y[i]);
            if (xx>xmax_cur)
               break;
            pl=pld;
         }
      if (dot>0) {
         for (i=ifirst;i<n;i+=idel) {
            xx=x[i];
            if (xx<xmin_cur)
               continue;
            if (mark) {
               set_marker(i);
            } else
               pldot(xx,y[i],dot);
            if (xx>xmax_cur)
               break;
         }
      }
      if (poldeg) {
         for (ipol1=ipoln=-1,i=ifirst;i<n;i++) {
            if (x[i]<xmin_cur)
               continue;
            if (x[i]>xmax_cur)
               break;
            if (ipol1<0) {
               ipol1=i;
               ipoln=0;
            }
            ipoln++;
         }
         print_coef=TRUE;
         poldeg_now = setpoly(poldeg);
         plpoly(x+ipol1,y+ipol1,ipoln,poldeg_now,xmin_cur,xmax_cur,DOWN);
         for (s=ss=xx=i=0;i<n;i++) {
            d=plpolv(x[i])-y[i];
            s+=d;
            ss+=d*d;
            if (fabs(d)>xx)
               xx=fabs(d);
         }
         plpolc(polcoef);
         plum(5,yl-15);
         d=sqrt(ss-s*s/n)/(n-1);
         plformat(.5,3.5,"Delta_max_=%g sd=%g (%.3g%% of the range)",xx,d,d*100/(ymax-ymin));
         if (print_coef)
            for (i=0;i<=poldeg_now;i++) {
               plformat(.5,.5-i-i,"%2d %+#8e",i,*(polcoef+i));
               printf("%2d %+#.28e\n",i,*(polcoef+i));
            }
         print_coef=FALSE;
      }
   }
}

void shrink(float f) {
   float d;
   d=(xmax_cur-xmin_cur)*f/2;
   xmin_cur-=d;
   xmax_cur+=d;
   d=(ymax_cur-ymin_cur)*f/2;
   ymin_cur-=d;
   ymax_cur+=d;
}

// __________ plevent __________
void plevent(float xpointer,float ypointer,int key) {
   static int numpos=0,help=0,expanding=FALSE;
   static int hair=0,mark_count=0,residuals=FALSE;
   static float area,xstart;
   int i,j,to_plotter=FALSE;
   int ifirst=0,idel=0;
   float d;
   long lng;
   FILE *out;

   if (!plget(EVENT_BUTTON))
      if (key<0)
         return;
   switch(key) {
      case F1:				// help
         if (help)
            pldraw();
         else {
            plpage();
            plset(LINESKIP,1.2);
            plum(5,5);
            plformat(.5,.5,
                     "F1:\thelp (press again to continue)\n"
                     "c : toggle connection lines between points\n"
                     "d : set polynomial degree to current number\n"
                     "D : set dot size\n"
                     "e : toggle plotting of even points only\n"
                     "f : fourier transform the data (back if number not 0)\n"
                     "g : toggle grid-plotting\n"
                     "I : differentiate\n"
                     "i : integrate\n"
                     "l : toggle labeling\n"
                     "m : print current x and y to stdout\n"
                     "M : print all x and y to stdout\n"
                     "o : toggle plotting of odd points only\n"
                     "O : output differences datafile\n"
                     "p : plot to file\n"
                     "P : plot to plotter\n"
                     "q : quit\n"
                     "r : toggle residual plotting\n"
                     "s : toggle stick mode\n"
                     "S : smooth\n"
                     "w : write out 4-byte integer binary\n"
                     "z : zoom out 10%\n"
                     "[0-9.-]     : used for entering a number\n"
                     "Escape      : clear current number\n"
                     "Left        : move left\n"
                     "Right       : move right\n"
                     "MS-Leftdrag : expand\n"
                     "MS-Left     : unexpand\n"
                     "MS-Middle   : track position\n"
                    );
         }
         help=!help;
         break;
      case '0':					// build number
      case '1':
      case '2':
      case '3':
      case '4':
      case '5':
      case '6':
      case '7':
      case '8':
      case '9':
      case '-':
      case '.':
         numstring[numpos++]=key;
         numstring[numpos]=0;
         sscanf(numstring,"%g",&number);
         plmess("current number: %g",number);
         return;
      case ' ': // degree 0 polynomial can be cleared with a space:
         *numstring = '\0';
         return;
      case 'c':
         conn=!conn;
         pldraw();
         break;
      case 'D':
         dot=number;
         ZDR
      case 'd': // calculate polynomial through the visible points
         poldeg=ROUND(number);
         ZDR
      case 'e':
         even=!even;
         ZDR
      case 'f':
         // test for power of 2:
         i=n;
         while (i>1) {
            int m=i/2;
            if (m+m!=i) {
               plmess("Cannot fft: nr of points not a power of 2");
               ZR
            }
            i=m;
         }
         plfft(y,n,number?0:1);
         //for (i=0;i<n/2;i++) { d=y[i]; y[i]=y[n-i]; y[n-i]=d; }
         //for (i=0;i<n/2;i++) { d=y[i]; y[i]=y[i+n/2]; y[i+n/2]=d; }
         extrema();
         ZDR
      case 'g':
         grid=!grid;
         ZDR
      case 'I':
         for (i=n-1;i>0;i--)
            y[i]-=y[i-1];
         y[0]=0;
         extrema();
         DR
      case 'i':
         for (d=i=0;i<n;i++) {
            d+=y[i];
            y[i]=d;
         }
         extrema();
         DR
      case 'S':
         j=(int)number;
         plsmooth(y,n,j);
         extrema();
         ZDR
      case 's':
         stickmode=!stickmode;
         DR
      case 'l':
         mark = ! mark;
         DR
      case 'm':
         printf("%d\t%g\t%g\n",mark_count++,xpointer,ypointer);
         fflush(stdout);
         break;
      case 'M':
         for (i=0; i<n; i++)
            printf("%g\t%g\n",x[i],y[i]);
         fflush(stdout);
         break;
      case 'o':
         odd=!odd;
         DR
      case 'O':
         if ((out=fopen(out_file,"wt"))==NULL) {
            plmess("Could not open %s",out_file);
            break;
         }
         j=odd||even?2:1;
         for (lng=0,i=odd?1:0;i<n;i+=j) {
            fprintf(out,"%ld\n",(long)y[i]-lng);
            lng=(int)y[i];
         }
         fclose(out);
         plmess("Wrote %s",out_file);
         break;
      case 'P':
         to_plotter=TRUE;
      case 'p':
         plend();
         plinit(xl>yl&&xl>150 ? PDFL : PDF,
                plot_file,
                A4,
                dx,dy,
                "H","ZD"
               );
         pldraw();
         plend();
         if (to_plotter)
            system(plot_command);
         plinit(X,"",xl+dx+5,yl+dy+hsym,dx,dy,"","");
         plloop();
         break;
      case 'q':
         plend();
         free(x);
         free(y);
         exit(0);
      case 'r':		// calculate residuals
         if (!residuals) {
            int poldg = poldeg;
            if (!poldg) {
               plmess("No polynomial defined");
               break;
            }
            poldg=0;
            for (i=0;i<n;i++)
               y[i]-=plpolv(x[i]);
            residuals=TRUE;
         } else {
            for (i=0;i<n;i++)
               y[i]+=plpolv(x[i]);
            residuals=FALSE;
         }
         extrema();
         ZDR
      case 'w':
         if ((out=fopen(bin_file,"wb"))==NULL) {
            plmess("Could not open %s",bin_file);
            break;
         }
         ifirst=odd?1:0;
         idel=even||odd?2:1;
         for (i=ifirst;i<n;i+=idel) {
            j=(int)((MAXINT-100)/ymax*y[i]);
            fwrite(&j,4,1,out);
         }
         fclose(out);
         plmess("Wrote %s",bin_file);
         break;
      case 'z':	// zoom out 10%
         shrink(.1);
         DR
      case Escape:
         plmess("");
         ZR
      case ArrowLeft:
         d=(xmax_cur-xmin_cur);
         xmin_cur+=d;
         xmax_cur+=d;
         DR
      case ArrowRight:
         d=(xmax_cur-xmin_cur);
         xmin_cur-=d;
         xmax_cur-=d;
         DR
      case MouseLeftDown:	// initialize rectangle
         plset(PLOTMODE,GXxor);
         expanding=TRUE;
         xmin_cur=xmax_cur=xpointer<xmin_cur?xmin_cur:xpointer;
         ymin_cur=ymax_cur=ypointer>ymax_cur?ymax_cur:ypointer;
         plrect(xmin_cur,ymin_cur,xmax_cur,ymax_cur);
         break;
      case MouseLeftUp:      // expand part in rect
         plset(PLOTMODE,GXcopy);
         pldraw();
         expanding=FALSE;
         break;
      case MouseDrag:		// change rectangle
         if (hair) {
            plhairs(xpointer,ypointer,TRUE,TRUE);
            for (area=0,i=ifirst;i<n;i+=idel) {
               if (x[i]<xstart)
                  continue;
               if (x[i]>xpointer)
                  break;
               area+=y[i];
            }
            plmess("x=%.9g y=%.9g area=%.9g y(x)=%.9g",
                   xpointer,ypointer,area,plpolv(xpointer));
         } else if (expanding) {
            plrect(xmin_cur,ymin_cur,xmax_cur,ymax_cur);  // replot previous rect, erasing it
            xmax_cur=xpointer;
            ymax_cur=ypointer;
            plrect(xmin_cur,ymin_cur,xmax_cur,ymax_cur);  // plot new rect
         }
         break;
      case MouseMiddleUp:
         hair=FALSE;
         plhairs(0,0,FALSE,FALSE);
         break;
      case MouseMiddleDown:
         hair=TRUE;
         xstart=xpointer;
         plhairs(xpointer,ypointer,TRUE,TRUE);
         break;
   }
}

int main(int argc, char *argv[]) {
   int nmax,i,bin=FALSE,wordlen=4;
   long k,datapoint=0,datalen=0,offset=0;
   FILE *tmp,*in;
   float xx,yy;
   str8 mm;
   char c,*p,*last;
   int y_only=FALSE;

   i=1;
   while (i<argc) {
      if (argv[i][0]=='-') {
         switch(argv[i][1]) {
            case '1':
               y_only=TRUE;
               i++;
               continue;
            case 'b':
               batch=1;
               i++;
               continue;
            case 'B':
               batch=2;
               i++;
               continue;
            case 'm':
               mark=TRUE;
               i++;
               continue;
            case 'c':
               conn=TRUE;
               i++;
               continue;
            case 's':
               stickmode=TRUE;
               i++;
               continue;
            case 'g':
               grid=TRUE;
               i++;
               continue;
            case 'l':
               leftdigits = atoi(argv[i+1]);
               i+=2;
               continue;
            case 'x':
               strcpy(xtext,argv[i+1]);
               i+=2;
               continue;
            case 'y':
               strcpy(ytext,argv[i+1]);
               i+=2;
               continue;
            case 't':
               strcpy(text,argv[i+1]);
               i+=2;
               continue;
            case 'p':
               strcpy(plot_file,argv[i+1]);
               i+=2;
               continue;
            case 'H':
               hsym=atof(argv[i+1]);
               if (hsym<.8)
                  hsym=.8;
               if (hsym>8)
                  hsym=8;
               i+=2;
               continue;
            case 'X':
               xl=yl=atoi(argv[i+1]);
               i+=2;
               continue;
            case 'Y':
               yl=atoi(argv[i+1]);
               i+=2;
               continue;
            case 'd':
               poldeg=atoi(argv[i+1]);
               sprintf(numstring,"%d",poldeg);
               i+=2;
               continue;
            case 'D':
               dot=atof(argv[i+1]);
               i+=2;
               if (dot<.01)
                  conn=TRUE;
               continue;
            case 'e':
               x1=atof(argv[i+1]);
               x2=atof(argv[i+2]);
               i+=3;
               continue;
            case 'h':
               print_help();
               exit(0);
               continue;
         }

         p=argv[i+1];
         last=p+strlen(p)-1;
         switch(*last) {
            case 'k':
               k=1024;
               *last='\0';
               break;
            case 'K':
               k=1024*wordlen;
               *last='\0';
               break;
            case 'm':
               k=1024*1024;
               *last='\0';
               break;
            case 'M':
               k=1024*1024*wordlen;
               *last='\0';
               break;
            case 'D':
               k=datalen*wordlen;
               *last='\0';
               break;
            case 'w':
               k=wordlen;
               *last='\0';
               break;
            case '0':
            case '1':
            case '2':
            case '3':
            case '4':
            case '5':
            case '6':
            case '7':
            case '8':
            case '9':
               k=1;
               break;
            default:
               fprintf(stderr,"Unknown count suffix %c\n",*last);
               exit(1);
         }
         xx=k*atoi(argv[i+1]);

         switch(argv[i][1]) {
            case 'o':
               offset=(int)xx;
               bin=TRUE;
               break;
            case 'n':
               datalen=(int)xx;
               bin=TRUE;
               break;
            case 'w':
               wordlen=(int)xx;
               bin=TRUE;
               break;
            default:
               fprintf(stderr,"Unknown option -%c\n",argv[i][1]);
         }
         i+=2;
      } else
         strcpy(in_file,argv[i++]);
   }

   if (!strcmp(in_file,"/tmp/XXXXXX")) {
      if (mkstemp(in_file) < 0) {
         fprintf(stderr,"Could not create temporary file\n");
         exit(1);
      }
      tmp=fopen(in_file,"wb");
      while (!feof(stdin)) {
         if (fread(&c,1,1,stdin))
            fwrite(&c,1,1,tmp);
      }
      fclose(tmp);
      if (!*text)
         strcpy(text,"standard input");
   } else {
      if (*plot_file == 0)
         strcpy(plot_file,*in_file ? in_file : "xyplot"); // plinit will attach the .eps or .pdf
      strcpy(out_file,in_file);
      strcat(out_file,".txt");
      strcpy(bin_file,in_file);
      strcat(bin_file,".out");
      if (!*text)
         strcpy(text,in_file);

   }
   strcat(plot_command,plot_file);
   strcat(plot_command,".pdf");
   if ((in = fopen(in_file,bin?"rb":"rt")) == NULL) {
      fprintf(stderr,"Input file %s not found\n",in_file);
      exit(1);
   }
   if (bin) {
      if (!datalen) {
         fseek(in,0,SEEK_END);
         datalen=ftell(in)/wordlen;
         fprintf(stderr,"%ld words (%ld remain after offset)\n",datalen,datalen-offset/wordlen);
         datalen-=offset/wordlen;
      }
      fseek(in,offset,SEEK_SET);
   }

   n=nmax=0;

next:
   if (!bin) {
      i=fgetc(in);
      if (i=='#') { // skip comment lines
         while(fgetc(in)!='\n')
            ;
         goto next;
      } else if (i=='\n') { // skip empty lines
         goto next;
      } else if (i!=EOF) {
         ungetc(i,in);
         if (y_only) {
            xx=n;
            i=fscanf(in,"%g",&yy);
         } else {
            i=fscanf(in,"%g%g",&xx,&yy);
            if (i!=2) {
               fprintf(stderr,"Illegal data in input file (n=%d)\n",n);
               exit(1);
            }
         }
         if (mark)
            fscanf(in,"%7s",mm);
         do
            i=fgetc(in);
         while (i!='\n');
      }
   } else
      i=fread(&datapoint,wordlen,1,in);

   if (i!=EOF) {
      n++;
      if (n>nmax) {
         nmax+=1000;
         x=(float *)realloc(x,nmax*sizeof(float));
         y=(float *)realloc(y,nmax*sizeof(float));
         if (!bin)
            mrk=(str8 *)realloc(mrk,nmax*sizeof(str8));
         if (!y) {
            fprintf(stderr,"Allocation error\n");
            exit(1);
         }
         for (i=nmax-1000;i<n;i++)
            x[i]=y[i]=0;
      }
      if (bin) {
         x[n-1]=n;
         // datapoint=((datapoint & 0xFFFF0000)>>16) | ((datapoint & 0xFFFF)<<16);
         y[n-1]=datapoint;
         // printf("%lx %lu\n",datapoint,datapoint);
      } else {
         x[n-1]=xx;
         y[n-1]=yy;
         if (mark)
            strcpy(mrk[n-1],mm);
      }
      if (!bin)
         goto next;
      if (n<datalen)
         goto next;
   }

   fclose(in);
   if (datalen)
      n=datalen;

   // check if these is a file with marker colors
   if ((in = fopen(".xycolors","rt")) != NULL) {
      while  (fscanf(in,"%c%g%g%g\n",
                     &mrkcol[ncolor].c,
                     &mrkcol[ncolor].red,
                     &mrkcol[ncolor].green,
                     &mrkcol[ncolor].blue)!=EOF
             ) {
         if (++ncolor>MAXCOLORS)
            break;
      }
   }

   // check if these is a file with windows
   if ((in = fopen(".xywindows","rt"))!=NULL)  {
      while  (fscanf(in,"%15s%g%g%[^\n]%*c",
                     win[nwin].id,
                     &win[nwin].low,
                     &win[nwin].high,
                     win[nwin].ident)!=EOF
             ) {
         nwin++;
         if (nwin>=WINMAX) {
            fprintf(stderr,"Too many windows\n");
            exit(1);
         }
      }
   }
   for (i=1;i<n;i++) {
      if (x[i]<x[i-1]) {
         fprintf(stderr,"unsorted data - you may loose data on expansion!\n");
         break;
      }
   }
   extrema();
   shrink(.1);
   if (x1!=MAXFLOAT)
      xmin_cur=x1;
   if (x2!=MAXFLOAT)
      xmax_cur=x2;
   dx = hsym*4+5;
   dy = hsym*3.6667+5;
   // allow for \n in text:
   p = text;
   while ((p=strstr(p,"\\n"))) {
      dy += hsym*2;
      p+=2;
   }

   if (batch) {
      plinit(xl>yl&&xl>150 ? PDFL : PDF,
             plot_file,
             A4,
             dx,dy,
             "H","ZD"
            );
      plset(HEIGHT,hsym);
      pldraw();
      plend();
      if ( batch == 2 )
         system(plot_command);
   } else {
      plinit(X,"",xl+dx+5,yl+dy+hsym*2,dx,dy,"","");
      plset(HEIGHT,hsym);
      plloop();
   }
   exit(0);
}

