#include <simplot.h>
#include <stdio.h>
#define MMTOPT (72./DOTSPERINCH) // factor to convert mm to point
void plend() {
   extern int P_landsc,P_driver,P_ended;
   extern float P_xbboxlo,P_ybboxlo,P_xbboxhi,P_ybboxhi,*P_stackptr;
   extern float P_ysize;
   extern FILE *P_file;
   extern int P_filter,P_pdf;
   extern char P_plotfilename[];
#ifdef linux

   extern Frame P_frame;
#endif

   long  bboxpos=40; // see simplotps
   int bytes_read,i;
   char *temp=(char *)malloc(512);
   if (P_ended)
      return;

   switch (P_driver) {
      case PS:
         fprintf(P_file,"s h\n%%%%EOF\n");
         fsetpos(P_file,&bboxpos);
         // write bounding box info
         // because of rotation by 90 degrees, translation by P_ysize in the
         // x-direction and scaling by MMTOPT:
         // xmin'=(P_ysize-ymax)*MMTOPT
         // ymin'=xmin
         // xmax'=(P_ysize-ymin)*MMTOPT
         // ymax'=xmax

         if (P_ybboxlo!=MAXFLOAT) {
            if (P_landsc) {
               fprintf(P_file,"%d %d %d %d ",
                       ((int)((P_ysize-P_ybboxhi)*MMTOPT)),
                       (int)(P_xbboxlo *MMTOPT),
                       ((int)((P_ysize-P_ybboxlo)*MMTOPT)+1),
                       (int)(P_xbboxhi *MMTOPT)+1);
            } else {
               fprintf(P_file,"%d %d %d %d ",
                       (int)(P_xbboxlo*MMTOPT),
                       (int)(P_ybboxlo*MMTOPT),
                       (int)(P_xbboxhi*MMTOPT+1),
                       (int)(P_ybboxhi*MMTOPT)+1);
            }
         }
         if (P_filter) {	// copy the plotfile to stdout
            bytes_read=fseek(P_file,0,0);
            bytes_read=1;
            while(bytes_read>0) {
               bytes_read=fread(temp,1,512,P_file);
               fwrite(temp,1,bytes_read,stdout);
            }
         }
         fclose(P_file);
         if (P_pdf) {
            // temp ends in <space><P_plotfilename>.eps
            strcpy(temp,"epstopdf ");	// epstopdf
            strcat(temp,P_plotfilename);	// epstopdf plot.eps
            i=strlen(temp)-9;		// length of plotfilename
            strcat(temp,"; rm ");	// epstopdf plot.eps; rm
            strncat(temp,temp+9,i);	// epstopdf plot.eps; rm plot.eps
            system(temp);
         }
         free(temp);
         break;
      case X:
#ifdef linux

         xv_destroy_safe(P_frame);
         break;
#endif

   }
   P_ended = TRUE; // signals that plend has been called; see P_end in plinit
   free(P_stackptr);
}

// $Id$
