#include <simpltsy.h>
#include <stdlib.h>
void plsmooth(float *a,int n,int k) {
   int i,j,m;
   float y,d,*c,*s;

   m = k/2;
   if (k<5 || n<m || !(k%2))
      P_err(27,P_nu2str(k)); // no of points must be one of 5 7 9 ...
   c=(float *)malloc((m+1)*sizeof(float));
   s=(float *)malloc( m   *sizeof(float));
   if (!s)
      P_err(41,"");
   d = m+m;
   y = (d*d-1)*(d+3);
   d = (m+1)*m*9-3;

   // initialize coefficients in c
   // because of symmetry only m+1 coefficients are needed
   for (i=0;i<=m;i++)
      c[i] = (d-15*i*i)/y;

   // get first m original points in s
   for (i=0;i<m;i++)
      s[i] = a[i];

   // smoothing loop. smoothed points are temporarily saved in s
   // until the corresponding original points are no longer needed
   for (i=m;i<n-m;i++) {
      for (y=0,j=-m;j<=m;j++)
         y+=c[abs(j)]*a[i+j];
      a[i-m]=s[0];
      for (j=0;j<m-1;j++)
         s[j]=s[j+1];
      s[m-1]=y;
   }
   for (d=y=i=0;i<m;i++) {
      a[n-m-m+i] = s[i];
      d+=a[i];
      y+=a[n-1-i];
   }
   // make first and last m point their average:
   for (d/=m,y/=m,i=0;i<m;i++) {
      a[i]=d;
      a[n-1-i]=y;
   }
   free(s);
   free(c);
}

// $Id$
