// Quasi-steady lap: tables of what a car can do (struct Car) on a driving line. Speeds m/s, accelerations g.
#include <math.h>
#include <stdlib.h>
#include <string.h>
#define NA 36
#define DA .1
#define G 9.81
typedef struct { int nv; const double *vg, *up, *dn, *gf, *co, *ay; double ts, red[8]; int ng; double ul, ub; double *fac; double ks,kd,cap; } Car;
static inline double cl(double v,double a,double b){return v<a?a:v>b?b:v;}
static inline int iv(const Car*c,double v,double*f){int lo=0,hi=c->nv-1;if(v<=c->vg[0]){*f=0;return 0;}if(v>=c->vg[hi]){*f=1;return hi-1;}while(hi-lo>1){int m=(lo+hi)/2;if(c->vg[m]<=v)lo=m;else hi=m;}*f=(v-c->vg[lo])/(c->vg[lo+1]-c->vg[lo]);return lo;}
static inline double l1(const double*t,int j,double f){return t[j]+(t[j+1]-t[j])*f;}
static double aymax(const Car*c,double v){double f;int j=iv(c,v,&f);return l1(c->ay,j,f)*c->ul;}
static double tab(const double*T,int j,double f,double ay,double bad){double u=ay/DA;int a=(int)u;if(a>NA-2)a=NA-2;double w=u-a;if(w>1)w=1;double r=0;
  for(int q=0;q<2;q++){double p0=T[(j+q)*NA+a],p1=T[(j+q)*NA+a+1];double z;if(fabs(p0)>50)z=bad;else if(fabs(p1)>50)z=p0+(bad-p0)*w;else z=p0+(p1-p0)*w;r+=(q?f:1-f)*z;}return r;}
static double gear(const Car*c,int g,double v){ // free acceleration in this gear, -99 when it can't be used
  if(v>c->red[g])return -99;double f;int j=iv(c,v,&f);const double*t=c->gf+g*c->nv;double a=t[j],b=t[j+1];if(a<-50&&b<-50){ // outside the measured range: too slow for the gear
     int k=j;while(k<c->nv&&t[k]<-50)k++;return k<c->nv?t[k]*.8:-99;}
  if(b<-50)return a; if(a<-50)return b; return a+(b-a)*f;}
typedef struct{int n;const double*k,*sl,*bk,*kv;double ds;const double*K;}Line;   // K: running sum of kv
double OFF=.5;   // metres a driver lets the car leave its line where a crest takes the grip away: a bend taken straight for T seconds at a (m/s2) misses it by a T T / 8, so light and heavy moments even out over that T
static inline double need(const Line*L,int i,double v,double*nz){double pull=fabs(L->k[i])*v*v;int h=(int)(v*.5*sqrt(8*OFF/(pull>1?pull:1))/L->ds),a0=i-h<0?0:i-h,b0=i+h+1>L->n?L->n:i+h+1;double z=1+(L->K[b0]-L->K[a0])/(b0-a0)*v*v/G;z=cl(z,.25,1.9);*nz=z;double a=fabs(L->k[i])*v*v/G-L->bk[i];return fabs(a)/z;}
static double cdrag(const Car*c,double v,double ay){double f;int j=iv(c,v,&f);double a=c->up[j*NA],b=c->up[(j+1)*NA];double r=l1((double[]){a,b},0,f)-tab(c->up,j,f,ay/c->ul,-.6);return r>0?r:0;}
static double extra(const Car*c,double v,double ay){ // some cars pull harder in a bend than on the straight (the loaded wheels take the torque the others can't): what the cornering table shows above the straight one, all of it from 1 g on
  double f;int j=iv(c,v,&f);double a=c->up[j*NA],b=c->up[(j+1)*NA];if(a<-9||b<-9)return 0;double m=-9;for(int g=0;g<c->ng;g++){double q=gear(c,g,v);if(q>m)m=q;}double e=l1((double[]){a,b},0,f)-m;return e>0?e*cl(ay,0,1):0;}
static double coast(const Car*c,double v){double f;int j=iv(c,v,&f);return l1(c->co,j,f);}
static double brake(const Car*c,double v,double ay){double f;int j=iv(c,v,&f);double r=tab(c->dn,j,f,ay/c->ul,0);double z=coast(c,v);r=r*c->ub;return r<z?r:z;}
typedef struct{double v,t,left;int g;double u,w;}St;
// The body on its springs over a crest or a dip, for dt seconds: u its height over the resting place above the road, w how fast that grows. Returns the mean load on the wheels, 1 at rest, 0 in the air.
// Springs, dampers (1.6 times as hard when they stretch) and the push the game gives a wheel hanging more than 5 cm over the road are its own (in ks, kd and the shape of load()).
int JUMP=1;
static double load(const Car*c,const Line*L,int i,double v,double dt,St*s){
  if(!JUMP)return 1;double up=v*v*L->kv[i],sum=0;if(up==0&&fabs(s->u)<1e-4&&fabs(s->w)<1e-3){s->u=s->w=0;return 1;}
  int m=(int)(dt/.0125)+1;double h=dt/m,hang=G/c->ks+.05;
  for(int q=0;q<m;q++){double f=G-c->ks*s->u-c->kd*(s->w>0?1.6:1)*s->w;if(f<0)f=0;double help=4*cl((s->u-hang)*G/1.45,0,G);s->w+=h*(f-G-help-up);s->u+=h*s->w;sum+=f;}
  return sum/m/G;}
// Push with that load: the engine's thrust can't be more than the driven wheels hold; a slope only pulls on a car that touches it.
static inline double thrust(const Car*c,double a,double roll,double ld){double t=a-roll;return roll+(t>c->cap*ld?c->cap*ld:t);}
static int bestgear(const Car*c,double v){int b=0;double m=-1e9;for(int g=0;g<c->ng;g++){double a=gear(c,g,v);if(a>m){m=a;b=g;}}return b;}
// one step of length ds from i to i+1
static void step(const Car*c,const Line*L,const double*vb,int i,St*s){
  double v=s->v<2?2:s->v,nz,ay=need(L,i,v,&nz);double dr=cdrag(c,v,ay)-extra(c,v,ay),sl=L->sl[i];double a=gear(c,s->g,v);
  if(s->left<=0){int up=0; if(s->g+1<c->ng){double b=gear(c,s->g+1,v*1.001); if(v>=c->red[s->g]*.985)up=2; else if(b>a+.005)up=1;}
    if(up){ // is a shift worth it before the next braking? 
      double d=0;int j=i;while(j+1<L->n&&vb[j]>v*1.004&&d<2.0*c->ts*v+1){j++;d+=L->ds;} if(d/v>1.6*c->ts+.05){s->g++;s->left=c->ts;a=gear(c,s->g,v);}}}
  double dt=L->ds/v,f=s->left>0?(s->left<dt?s->left/dt:1):0; double drive=a<-50?-.1:a; double roll=coast(c,v),ld=load(c,L,i,v,dt,s);double ax=f*roll+(1-f)*thrust(c,drive,roll,ld)-dr-sl*ld; double v2=v*v+2*ax*G*L->ds;double vn=v2>4?sqrt(v2):2; double lim=c->red[c->ng-1]; if(vn>lim)vn=lim; if(s->left<=0||f<1){if(vn>c->red[s->g])vn=c->red[s->g];}
  s->left-=dt;if(s->left<0)s->left=0; if(vn>vb[i+1])vn=vb[i+1]; s->t+=2*L->ds/(v+vn); s->v=vn;}
// forward from i0 till the speed meets the braking curve; returns the meeting index
static int run(const Car*c,const Line*L,const double*vb,int i0,St*s,int maxn,double*vout){int i=i0;for(;i+1<L->n&&i-i0<maxn;){step(c,L,vb,i,s);i++;if(vout)vout[i]=s->v;if(s->v>=vb[i]*.9999)break;}return i;}
double lap(const Car*c,const Line*L,double v0,int g0,double t0,double s0,double*v,double*tt,double*work){
  int n=L->n;double*vb=work,*K=work+n+1;K[0]=0;for(int i=0;i<n;i++)K[i+1]=K[i]+L->kv[i];Line own=*L;own.K=K;L=&own;
  for(int i=0;i<n;i++){double lo=2,hi=c->red[c->ng-1];double nz,a=need(L,i,hi,&nz);if(a>aymax(c,hi)){for(int q=0;q<26;q++){double m=.5*(lo+hi);if(need(L,i,m,&nz)>aymax(c,m))hi=m;else lo=m;}vb[i]=lo;}else vb[i]=hi;}
  for(int i=n-2;i>=0;i--){double w=vb[i+1],nz,ay=need(L,i+1,w,&nz);double b=-brake(c,w,ay)*(nz<1?nz:1)+L->sl[i];double vv=sqrt(fmax(1,w*w+2*b*G*L->ds));if(vv<vb[i])vb[i]=vv;}
  St s={v0,0,0,g0,0,0};int i=0;v[0]=v0;tt[0]=0;
  if(t0>0){int m=(int)(s0/L->ds);if(m>n-2)m=n-2;for(int j=1;j<=m;j++){v[j]=v0;tt[j]=t0;}i=m;s.v=v0<vb[m]?v0:vb[m];s.t=t0-(s0-m*L->ds)/v0;v[m]=s.v;tt[m]=s.t;}
  // from rest: the launch, or a rolling start
  int first=1;
  while(i<n-1){
    if(s.v<vb[i]*.9999||first){first=0; // accelerate to the braking curve, best starting gear is chosen at corner exits below
      St a=s;int m=run(c,L,vb,i,&a,1<<30,0);St b=s;for(int j=i;j<m;j++){step(c,L,vb,j,&b);v[j+1]=b.v;tt[j+1]=b.t;}s=b;i=m;continue;}
    // on the limit curve: can the car follow it? try staying on it; if not, start an acceleration in the best gear
    double vv=s.v,nz,ay=need(L,i,vv,&nz);double dr=cdrag(c,vv,ay)-extra(c,vv,ay);int g=bestgear(c,vv);St h=s;double ld=load(c,L,i,vv,L->ds/vv,&h);double ax=thrust(c,gear(c,g,vv),coast(c,vv),ld)-dr-L->sl[i]*ld;double vn=sqrt(fmax(4,vv*vv+2*ax*G*L->ds));
    if(vn>=vb[i+1]){s.u=h.u;s.w=h.w;s.t+=2*L->ds/(vv+vb[i+1]);s.v=vb[i+1];s.g=bestgear(c,s.v);s.left=0;i++;v[i]=s.v;tt[i]=s.t;continue;}
    // choose the gear for this exit by looking ahead
    int bg=g;if(c->ts>.05){double bt=1e18;int M=0;St S[4];int I[4];int ng=0;for(int q=0;q<4&&g+q<c->ng;q++){S[q]=s;S[q].g=g+q;S[q].left=0;I[q]=run(c,L,vb,i,&S[q],700,0);if(I[q]>M)M=I[q];ng++;}
      for(int q=0;q<ng;q++){double t=S[q].t;for(int j=I[q];j<M;j++)t+=2*L->ds/(vb[j]+vb[j+1]); t-=(S[q].v-S[0].v)*(I[q]==M&&S[q].v<vb[I[q]]*.9999?200/(S[q].v*S[q].v):0); if(t<bt){bt=t;bg=g+q;}}}
    s.g=bg;s.left=0;{int m0=i;do{step(c,L,vb,i,&s);i++;v[i]=s.v;tt[i]=s.t;}while(i<n-1&&s.v<vb[i]*.9999);(void)m0;}
  }
  return s.t;}
// all cars on all lines. offL: start of each line in the arrays. out: nc*nl*6 = total time (1e6 minus the speed reached if the goal is never held), first lap or mean speed at the radars, second lap, top speed, starting gear, slowest speed once under way; vout optional (one car, one line)
int gstart=1;   // starting gears to try; record drivers start in first
double HOLD=1.;   // seconds above the goal: the game compares the goal with the lowest of the last 60 frames (gs_car_state.cpp, SustainedSpeed), a radar with that of the last 16; the records' rules ask for 60 frames a second
static double score(const Line*L,const double*v,const double*t,double T,double goal,int nm,const int*mk,double*avg){ // reach a speed, or pass the radars
  if(goal<=0)return T; if(nm==0){*avg=0;double from=-1;for(int i=1;i<L->n;i++){if(v[i]<goal){from=-1;continue;}if(from<0){double f=v[i-1]<goal?(goal-v[i-1])/(v[i]-v[i-1]+1e-9):0;from=t[i-1]+f*(t[i]-t[i-1]);}if(t[i]>=from+HOLD)return from+HOLD;}return 1e6-v[L->n-1];}
  double a=0;for(int j=0;j<nm;j++){int e=mk[j]<L->n?mk[j]:L->n-1;double low=v[e];for(int i=e-1;i>0&&t[i]>=t[e]-HOLD*16/60;i--)if(v[i]<low)low=v[i];a+=low;}*avg=a/nm;int e=mk[nm-1]<L->n?mk[nm-1]:L->n-1;return t[e];}
void laps(int nc,int nv,const double*vg,const double*up,const double*dn,const double*gf,const double*co,const double*ay,const double*ts,const double*red,const int*ng,const double*sus,double ul,double ub,
  int nl,const int*offL,const int*nL,const double*ds,const int*li,const double*nlaps,const double*k,const double*sl,const double*bk,const double*kv,const double*lau,const double*goal,const int*offM,const int*nM,const int*marks,const unsigned char*mask,double*out,double*vout){
  int mx=0;for(int l=0;l<nl;l++)if(nL[l]>mx)mx=nL[l];mx+=200;
#pragma omp parallel
  {double*w=malloc(16*mx+64),*v=malloc(8*mx),*t=malloc(8*mx);
#pragma omp for collapse(2) schedule(dynamic,4)
  for(int l=0;l<nl;l++)for(int a=0;a<nc;a++){double*o=out+(a*nl+l)*6;o[0]=-1;if(mask&&!mask[a*nl+l])continue;
    Car c={nv,vg,up+a*nv*NA,dn+a*nv*NA,gf+a*8*nv,co+a*nv,ay+a*nv,ts[a],{0},ng[a],ul,ub,0,sus[a*3],sus[a*3+1],sus[a*3+2]};for(int q=0;q<c.ng*nv;q++)if(c.gf[q]-c.co[q%nv]>c.cap)c.cap=c.gf[q]-c.co[q%nv];for(int g=0;g<8;g++)c.red[g]=red[a*8+g];
    Line L={nL[l],k+offL[l],sl+offL[l],bk+offL[l],kv+offL[l],ds[l]};double T=1e18;int bg=0;const double*La=lau+a*9;int reach=goal[l]>0&&nM[l]==0;int full=L.n,end=full;Line L0=L;int X=(int)((100+(reach?1.05*goal[l]*HOLD:0))/L.ds);double*bk4=0;if(reach){bk4=calloc(4*(full+X+4),8);}
    for(int g=0;g<gstart;g++)if(La[g*3]>0){double av=0,q=1e18;int e=full;
      if(reach){for(e=(int)(160/L.ds);;e+=(int)(24/L.ds)){if(e>full)e=full;{int m=e+X;for(int i=0;i<m;i++){int in=i<e;bk4[i]=in?L0.k[i]:0;bk4[(full+X+4)+i]=in?L0.sl[i]:0;bk4[2*(full+X+4)+i]=in?L0.bk[i]:0;bk4[3*(full+X+4)+i]=in?L0.kv[i]:0;}L.k=bk4;L.sl=bk4+(full+X+4);L.bk=bk4+2*(full+X+4);L.kv=bk4+3*(full+X+4);L.n=m;}q=score(&L,v,t,lap(&c,&L,14.,(int)La[g*3+2],La[g*3],La[g*3+1],v,t,w),goal[l],0,marks,&av);if(q<1e5||e==full)break;}e=L.n;L=L0;}
      else q=score(&L,v,t,lap(&c,&L,14.,(int)La[g*3+2],La[g*3],La[g*3+1],v,t,w),goal[l],nM[l],marks+offM[l],&av);
      if(q<T){T=q;bg=g;end=e;}}
    if(reach){int e=end-X;for(int i=0;i<end;i++){int in=i<e;bk4[i]=in?L0.k[i]:0;bk4[(full+X+4)+i]=in?L0.sl[i]:0;bk4[2*(full+X+4)+i]=in?L0.bk[i]:0;bk4[3*(full+X+4)+i]=in?L0.kv[i]:0;}L.k=bk4;L.sl=bk4+(full+X+4);L.bk=bk4+2*(full+X+4);L.kv=bk4+3*(full+X+4);L.n=end;}{double av=0;T=lap(&c,&L,14.,(int)La[bg*3+2],La[bg*3],La[bg*3+1],v,t,w);T=score(&L,v,t,T,goal[l],nM[l],marks+offM[l],&av);o[1]=av;}o[4]=bg+1;{double mn=1e9;int seen=0;for(int i=0;i<L.n;i++){if(t[i]>6||v[i]>30)seen=1;if(seen&&v[i]<mn)mn=v[i];}o[5]=mn;}double tm=0;for(int i=0;i<L.n;i++)if(v[i]>tm)tm=v[i];
    if(li[l]>0){double t1=t[li[l]];o[1]=t1;o[2]=T-t1;T=t1+(nlaps[l]-1)*(T-t1);}o[0]=T;o[3]=tm;if(vout&&nc==1&&nl==1){memcpy(vout,v,8*L.n);}free(bk4);}
  free(w);free(v);free(t);}
}
