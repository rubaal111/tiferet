// El movimiento de un cuadro al siguiente, fino: Lucas-Kanade por pirámide con ventana gaussiana en cada punto de una rejilla, y donde el punto no es seguro, lo de sus vecinos.
// Es la misma cuenta que flujoEntre + alisaFlujo de la mesa, escrita en C para que alcance a correr en todos los cuadros de la toma. Sin bibliotecas: se compila a WebAssembly con clang.
#define NIV 5
#define PAD 14
#define MAXL (420+2*PAD)
#define MAXG (120*120)
#define R 4
#define M (2*R+1)
typedef unsigned char u8; typedef signed short i16;
static float pool[2][2*MAXL*MAXL]; typedef struct { int w,h,s; float*p; } Im; static Im P[2][NIV]; static int nl;
static float c_[2][MAXG], tz_[MAXG], D_[2][2*MAXG], Mm[2*MAXG], Nn[2*MAXG]; static float G2[M*M], gs; static float ent[2][MAXL*MAXL];
#ifdef __wasm__
#define X_ __attribute__((visibility("default")))
static float fabs_(float x){return __builtin_fabsf(x);} static float sqrt_(float x){return __builtin_sqrtf(x);} static float floor_(float x){return __builtin_floorf(x);}
void* memset(void*d,int v,unsigned long n){u8*p=d;while(n--)*p++=v;return d;} void* memcpy(void*d,const void*s,unsigned long n){u8*p=d;const u8*q=s;while(n--)*p++=*q++;return d;}
#else
#include <math.h>
#include <string.h>
#define X_
#define fabs_ fabsf
#define sqrt_ sqrtf
#define floor_ floorf
#endif
static float ex(float x){ if(x<-20)return 0; x=1+x/1024; for(int i=0;i<10;i++)x*=x; return x; }
X_ float* entrada(int i){ return ent[i]; }
X_ float* salida(int i){ return D_[i]; }
X_ float* cree(int i){ return i<2?c_[i]:tz_; }
static void orla(Im*m){ int w=m->w,h=m->h,s=m->s; for(int y=0;y<h;y++){ float*r=m->p+y*s; for(int x=1;x<=PAD;x++){ r[-x]=r[0]; r[w-1+x]=r[w-1]; } } for(int y=1;y<=PAD;y++)for(int x=-PAD;x<w+PAD;x++){ m->p[-y*s+x]=m->p[x]; m->p[(h-1+y)*s+x]=m->p[(h-1)*s+x]; } }
/* la pirámide de la imagen i (gris en ent[i], con el contraste de la vista de los modelos: un stop, 0.17) */
X_ void pon(int i,int w,int h){ float*q=pool[i]; nl=0; int W=w,H=h; for(int l=0;l<NIV;l++){ Im*m=&P[i][l]; m->w=W; m->h=H; m->s=W+2*PAD; m->p=q+PAD*m->s+PAD; q+=m->s*(H+2*PAD);
    if(!l){ for(int y=0;y<H;y++)for(int x=0;x<W;x++)m->p[y*m->s+x]=ent[i][y*w+x]; }
    else { Im*a=&P[i][l-1]; for(int y=0;y<H;y++){ float*o=m->p+y*m->s,*u=a->p+2*y*a->s,*v=u+a->s; for(int x=0;x<W;x++)o[x]=(u[2*x]+u[2*x+1]+v[2*x]+v[2*x+1])*.25f; } }
    orla(m); nl++; if((W<H?W:H)<16)break; W>>=1; H>>=1; } }
static inline const float* esq(const Im*m,float x,float y,float*fx,float*fy){ float lx=-(PAD-1.f),hx=m->w+PAD-2.f-2*R,ly=lx,hy=m->h+PAD-2.f-2*R; x=x<lx?lx:x>hx?hx:x; y=y<ly?ly:y>hy?hy:y; int i=(int)floor_(x),j=(int)floor_(y); *fx=x-i; *fy=y-j; return m->p+j*m->s+i; }
static inline void parche(const Im*m,float x,float y,float*o){ float s,t; const float*p=esq(m,x-R,y-R,&s,&t); float a=(1-s)*(1-t),b=s*(1-t),c=(1-s)*t,d=s*t; int S=m->s; for(int j=0;j<M;j++,p+=S,o+=M)for(int i=0;i<M;i++)o[i]=a*p[i]+b*p[i+1]+c*p[i+S]+d*p[i+S+1]; }
/* de la imagen a a la b: D (fracciones del cuadro), c (qué tan seguro) */
static void sigue(int a,int b,int gw,int gh,float*D,float*c,int its){ int n=gw*gh; memset(D,0,8ul*n); if(!gs){ int k=0; for(int y=-R;y<=R;y++)for(int x=-R;x<=R;x++,k++){ G2[k]=ex(-(x*x+y*y)/(float)(R*R)); gs+=G2[k]; } }
  for(int l=nl-1;l>=0;l--){ const Im*Pa=&P[a][l],*Pb=&P[b][l]; int W=Pa->w,H=Pa->h; float T[M*M],GX[M*M],GY[M*M],xp[M*M],xm[M*M],yp[M*M],ym[M*M],Q[M*M];
    for(int gy=0;gy<gh;gy++)for(int gx=0;gx<gw;gx++){ int k=gy*gw+gx; float cx=(gx+.5f)/gw*W-.5f,cy=(gy+.5f)/gh*H-.5f; parche(Pa,cx,cy,T); parche(Pa,cx+1,cy,xp); parche(Pa,cx-1,cy,xm); parche(Pa,cx,cy+1,yp); parche(Pa,cx,cy-1,ym);
      float mx=0,my=0,mt=0,sxx=0,sxy=0,syy=0; for(int i=0;i<M*M;i++){ GX[i]=(xp[i]-xm[i])*.5f; GY[i]=(yp[i]-ym[i])*.5f; mx+=GX[i]*G2[i]; my+=GY[i]*G2[i]; mt+=T[i]*G2[i]; } mx/=gs; my/=gs; mt/=gs;
      for(int i=0;i<M*M;i++){ GX[i]-=mx; GY[i]-=my; T[i]-=mt; sxx+=G2[i]*GX[i]*GX[i]; sxy+=G2[i]*GX[i]*GY[i]; syy+=G2[i]*GY[i]*GY[i]; }
      float e=2e-4f*gs,tr=(sxx+syy)*.5f,df=(sxx-syy)*(sxx-syy)*.25f+sxy*sxy; df=sqrt_(df); float lm=(tr-df)/gs,a1=sxx+e,d1=syy+e,det=a1*d1-sxy*sxy,dx=D[2*k]*W,dy=D[2*k+1]*H,x0=dx,y0=dy;
      for(int it=0;it<its;it++){ parche(Pb,cx+dx,cy+dy,Q); float bx=0,by=0; for(int i=0;i<M*M;i++){ float d=Q[i]-T[i]; bx+=G2[i]*GX[i]*d; by+=G2[i]*GY[i]*d; } float ux=-(d1*bx-sxy*by)/det,uy=-(a1*by-sxy*bx)/det; dx+=ux; dy+=uy; if(ux*ux+uy*uy<1e-4f)break; }
      float q=sqrt_((dx-x0)*(dx-x0)+(dy-y0)*(dy-y0)); if(q>3){ dx=x0+(dx-x0)*3/q; dy=y0+(dy-y0)*3/q; }
      parche(Pb,cx+dx,cy+dy,Q); float md=0,s=0; for(int i=0;i<M*M;i++){ Q[i]-=T[i]; md+=G2[i]*Q[i]; } md/=gs; for(int i=0;i<M*M;i++)s+=G2[i]*(Q[i]-md)*(Q[i]-md); float res=sqrt_(s/gs),ux=cx+dx,uy=cy+dy; int fuera=ux<-1||uy<-1||ux>W||uy>H; D[2*k]=dx/W; D[2*k+1]=dy/H; float z=lm/(lm+6e-4f); if(!l)tz_[k]=z; c[k]=fuera?0:z*ex(-(res/.05f)*(res/.05f)); }
    /* mediana de 3×3 con peso, y luego una membrana: donde el punto es seguro se queda; donde no, toma lo de sus vecinos */
    for(int k2=0;k2<2;k2++)for(int y=0;y<gh;y++)for(int x=0;x<gw;x++){ float v[9],w[9],t=0; int m=0; for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++){ int X=x+i,Y=y+j; if(X<0||Y<0||X>=gw||Y>=gh)continue; int q=Y*gw+X; float a_=D[2*q+k2],b_=c[q]+.02f; int p=m++; while(p&&v[p-1]>a_){ v[p]=v[p-1]; w[p]=w[p-1]; p--; } v[p]=a_; w[p]=b_; t+=b_; } float s=0; for(int p=0;p<m;p++){ s+=w[p]; if(s>=t*.5f){ Mm[2*(y*gw+x)+k2]=v[p]; break; } } }
    for(int i=0;i<2*n;i++)D[i]=Mm[i]; float*Da=D,*Na=Nn;
    for(int it=0;it<24;it++){ for(int y=0;y<gh;y++)for(int x=0;x<gw;x++){ int k=y*gw+x; float sx=0,sy=0,s=0;
#define V_(q) { sx+=Da[2*(q)]; sy+=Da[2*(q)+1]; s++; }
        if(x)V_(k-1) if(x<gw-1)V_(k+1) if(y)V_(k-gw) if(y<gh-1)V_(k+gw) float w=c[k]/(c[k]+.25f); Na[2*k]=w*Mm[2*k]+(1-w)*sx/s; Na[2*k+1]=w*Mm[2*k+1]+(1-w)*sy/s; } float*z=Da; Da=Na; Na=z; }
    if(Da!=D)for(int i=0;i<2*n;i++)D[i]=Da[i]; } }
/* las dos direcciones entre las dos imágenes puestas */
X_ void dos(int gw,int gh,int its){ sigue(0,1,gw,gh,D_[0],c_[0],its); sigue(1,0,gw,gh,D_[1],c_[1],its); }
/* la que era la segunda pasa a ser la primera: solo hay que poner la nueva */
X_ void pasa(void){ for(int l=0;l<nl;l++){ Im*a=&P[0][l],*b=&P[1][l]; memcpy(pool[0]+(a->p-pool[0]-PAD*a->s-PAD),pool[1]+(b->p-pool[1]-PAD*b->s-PAD),4ul*b->s*(b->h+2*PAD)); } }
