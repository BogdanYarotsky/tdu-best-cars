// Racing line: least squared curvature inside the road's width. ADMM on a banded system. One pass: the caller moves the road to the new line and calls again.
#include <math.h>
#include <stdlib.h>
#include <string.h>
// k0: curvature of the present line, ds: its steps, lo and hi: bounds of the offset along the left normal; out: offsets x. closed is unused
static void qp(int n,const double*k0,const double*ds,const double*lo,const double*hi,double*x,int it,double wlen,int closed,const double*lam,const double*W){
  // minimise sum ds*(k0 + D2 x)^2 + wlen*sum (dx/ds)^2*ds ; pentadiagonal H; closed is handled by wrapping the caller's data
  double*a0=calloc(n,8),*a1=calloc(n,8),*a2=calloc(n,8),*f=calloc(n,8);
  for(int i=1;i<n-1;i++){double h1=ds[i-1],h2=ds[i],hm=.5*(h1+h2);double c0=1/(h1*hm),c2=1/(h2*hm),c1=-(c0+c2)+k0[i]*k0[i]; // curvature of an offset line, first order
    double w=W?hm*W[i]:hm; a0[i-1]+=w*c0*c0;a0[i]+=w*c1*c1;a0[i+1]+=w*c2*c2;a1[i-1]+=w*c0*c1;a1[i]+=w*c1*c2;a2[i-1]+=w*c0*c2; f[i-1]+=w*c0*k0[i];f[i]+=w*c1*k0[i];f[i+1]+=w*c2*k0[i];}
  if(lam)for(int i=1;i<n-1;i++){double hm=.5*(ds[i-1]+ds[i]);f[i]+=-lam[i]*k0[i]*hm*.5;} // shorter is better: an offset x to the inside of a bend of curvature k0 takes k0*x off the length
  if(lam)for(int i=0;i<n-1;i++){double w=.5*(lam[i]+lam[i+1])/ds[i]*.5;a0[i]+=w;a0[i+1]+=w;a1[i]-=w;}
  for(int i=0;i<n-1;i++){double w=wlen/ds[i];a0[i]+=w;a0[i+1]+=w;a1[i]-=w;}
  double tr=0;for(int i=0;i<n;i++)tr+=a0[i];tr/=n;double rho=tr*2e-3;
  double*d=malloc(8*n),*l1=calloc(n,8),*l2=calloc(n,8),*z=malloc(8*n),*u=calloc(n,8),*b=malloc(8*n);
  for(int rep=0;rep<3;rep++){
    for(int i=0;i<n;i++){double v=a0[i]+rho+1e-12;if(i>0)v-=l1[i]*l1[i]*d[i-1];if(i>1)v-=l2[i]*l2[i]*d[i-2];d[i]=v; if(i+1<n){double e=a1[i];if(i>0)e-=l1[i]*l2[i+1]*d[i-1];l1[i+1]=e/v;} if(i+2<n)l2[i+2]=a2[i]/v;}
    for(int i=0;i<n;i++)z[i]=fmin(hi[i],fmax(lo[i],x[i]));
    for(int k=0;k<it;k++){
      for(int i=0;i<n;i++){b[i]=-f[i]+rho*(z[i]-u[i]);if(i>0)b[i]-=l1[i]*b[i-1];if(i>1)b[i]-=l2[i]*b[i-2];}
      for(int i=0;i<n;i++)b[i]/=d[i];
      for(int i=n-1;i>=0;i--){if(i+1<n)b[i]-=l1[i+1]*b[i+1];if(i+2<n)b[i]-=l2[i+2]*b[i+2];}
      for(int i=0;i<n;i++){double v=1.6*b[i]+(-.6)*z[i];double zz=fmin(hi[i],fmax(lo[i],v+u[i]));u[i]+=v-zz;z[i]=zz;}
    }
    memcpy(x,z,8*n); double s=rep==0?6:1.0/20; rho*=s; for(int i=0;i<n;i++)u[i]/=s;
  }
  free(a0);free(a1);free(a2);free(f);free(d);free(l1);free(l2);free(z);free(u);free(b);
}
void line_qp(int n,const double*k0,const double*ds,const double*lo,const double*hi,double*x,int it,double wlen){qp(n,k0,ds,lo,hi,x,it,wlen,0,0,0);}
void line_qp2(int n,const double*k0,const double*ds,const double*lo,const double*hi,double*x,int it,double wlen,const double*lam,const double*W){qp(n,k0,ds,lo,hi,x,it,wlen,0,lam,W);}
// allowed offsets at each line point: stay within the half width hw of the centre polyline (window of +-win points round idx)
void bounds(int n,const double*px,const double*pz,const double*nx,const double*nz,int m,const double*cx,const double*cz,const double*hw,const int*idx,int win,double*lo,double*hi){
  const double st=.25;const int S=100;
#pragma omp parallel for schedule(static,64)
  for(int i=0;i<n;i++){int a=idx[i]-win,b=idx[i]+win;if(a<0)a=0;if(b>m-2)b=m-2;char ok[2*100+1];
    for(int s=-S;s<=S;s++){double x=px[i]+nx[i]*s*st,z=pz[i]+nz[i]*s*st;int g=0;
      for(int j=a;j<=b;j++){double ex=cx[j+1]-cx[j],ez=cz[j+1]-cz[j],l=ex*ex+ez*ez,t=l>0?((x-cx[j])*ex+(z-cz[j])*ez)/l:0;t=t<0?0:t>1?1:t;double dx=x-cx[j]-t*ex,dz=z-cz[j]-t*ez;if(dx*dx+dz*dz<=hw[j]*hw[j]){g=1;break;}}
      ok[s+S]=g;}
    int c=0;if(!ok[S]){int f=0;for(int k=1;k<=S&&!f;k++){if(ok[S+k]){c=k;f=1;}else if(ok[S-k]){c=-k;f=1;}}if(!f){lo[i]=hi[i]=0;continue;}}
    int l=c,h=c;while(l>-S&&ok[S+l-1])l--;while(h<S&&ok[S+h+1])h++;lo[i]=l*st;hi[i]=h*st;}
}
void nearest(int m,const double*cx,const double*cz,int n,const double*x,const double*z,int win,int*idx){int j=0;for(int i=0;i<n;i++){int a=j-3<0?0:j-3,b=j+win>m?m:j+win,q=a;double d=1e30;for(int k=a;k<b;k++){double u=cx[k]-x[i],w=cz[k]-z[i],e=u*u+w*w;if(e<d){d=e;q=k;}}j=q;idx[i]=q;}}
