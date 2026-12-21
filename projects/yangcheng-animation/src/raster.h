#pragma once
#include "glass.h"
// 双视锥光栅化，江面另算镜像机位。所有照明值为线性空间。
struct Pix{F x,y,k;V col;};
struct Raster{
 int w=0,h=0; const Stage* scene=nullptr; vector<V> under; vector<V> rgb;vector<F> depth;Camera c;
 // Only one tower block can be in mid-transition. Retain its depth
 // independently. An almost invisible parapet must never cut a solid
 // hole out of a luminous stroke passing behind it.
 vector<V> covered;vector<F> frontDepth;
 F front=-1;
 void resize(int W,int H){w=W;h=H;rgb.resize(w*h);depth.resize(w*h);fill(depth.begin(),depth.end(),-1);}
 Pix px(const Vert& u,bool mirror=false)const{
  V p=u.p;if(mirror)p.y=-p.y;
  V d=p-c.target;F D=c.range-dot(d,c.view),k=c.range/D;
  return {w*.5f+w/c.sw*dot(d,c.right)*k,h*.5f-w/c.sw*dot(d,c.up)*k,k,u.c};
 }
 void draw(const Tri &t,bool mirror=false){
  Pix a=px(t.a,mirror),b=px(t.b,mirror),c=px(t.c,mirror);
  if(a.k<=0||b.k<=0||c.k<=0)return;
  if(min({a.x,b.x,c.x})>=w||max({a.x,b.x,c.x})<0||min({a.y,b.y,c.y})>=h||max({a.y,b.y,c.y})<0)return;
  F dx1=b.x-a.x,dx2=c.x-a.x,dy1=b.y-a.y,dy2=c.y-a.y;
  F det=dx1*dy2-dy1*dx2;
  if(fabsf(det)<.0001)return;
  F inv=1/det;
  bool tex=t.material>=0;const Skin* smat=tex?&scene->skins[t.material]:nullptr;
  F lod=tex?clamp(log2f(max(.5f,15.83f*this->c.sw/(w*(a.k+b.k+c.k)*.33333f*smat->facet))),0.f,4.98f):0;
  F dk=((b.k-a.k)*dy2-(c.k-a.k)*dy1)*inv;
  F dv=((c.k-a.k)*dx1-(b.k-a.k)*dx2)*inv;
  V du=((b.col-a.col)*dy2-(c.col-a.col)*dy1)*inv;
  V dc=((c.col-a.col)*dx1-(b.col-a.col)*dx2)*inv;
  Pix lo=a,mi=b,hi=c;
  if(mi.y<lo.y)swap(lo,mi);if(hi.y<mi.y)swap(hi,mi);if(mi.y<lo.y)swap(lo,mi);
  int y0=max(0,(int)ceilf(lo.y-.5f)),y1=min(h,(int)ceilf(hi.y-.5f));if(y1<=y0)return;
  F M=(hi.x-lo.x)/(hi.y-lo.y);
  for(int j=0;j<2;j++){
   Pix p=j?mi:lo,q=j?hi:mi;
   int ya=max(y0,(int)ceilf(p.y-.5f)),yb=min(y1,(int)ceilf(q.y-.5f));
   if(ya>=yb)continue;
   F m=(q.x-p.x)/(q.y-p.y);
   for(int y=ya;y<yb;y++){
    F yy=y+.5f;
    F xa=lo.x+(yy-lo.y)*M,xb=p.x+(yy-p.y)*m;
    int x0=max(0,(int)ceilf(min(xa,xb)-.5f)),x1=min(w,(int)ceilf(max(xa,xb)-.5f));if(x1<=x0)continue;
    F k=a.k+dk*(x0+.5f-a.x)+dv*(yy-a.y);
    V co=a.col+du*(x0+.5f-a.x)+dc*(yy-a.y);
    int i=y*w+x0;
    for(int x=x0;x<x1;x++,i++,k+=dk,co+=du){
     if(k>=depth[i]){
       depth[i]=k;
       V val=tex?glassMap.color(*smat,co.x,co.y,lod):co;
       if(front<=0){rgb[i]=t.alpha>=1.f?val:mix(under[i],val,t.alpha);}
       else if(k<frontDepth[i]){
          rgb[i]=covered[i]+(val-under[i])*((1-front)*t.alpha);
       }else rgb[i]=t.alpha>=1.f?val:mix(covered[i],val,t.alpha);
      }
    }
   }
  }
 }
 void lettering(const Stage&s,bool mirror){
  int first=-1,last=-1;
  for(int i=s.backStart;i<s.backEnd;i++){
   if(s.tris[i].alpha>=1)draw(s.tris[i],mirror);
   else{if(first<0)first=i;last=i;}
  }
  under=rgb;
  if(first>=0){
    frontDepth=depth;
    for(int k=first;k<=last;k++)if(s.tris[k].alpha<1)draw(s.tris[k],mirror);
    swap(depth,frontDepth);covered=rgb;front=s.tris[first].alpha;
  }
  for(int k=s.backEnd;k<(int)s.tris.size();k++)draw(s.tris[k],mirror);
  front=-1;
 }
 V tap(int x,int y)const{return rgb[clamp(y,0,h-1)*w+clamp(x,0,w-1)];}
 V sample(F x,F y)const{
   int a=floorf(x),b=floorf(y);F u=x-a,v=y-b;
   return mix(mix(tap(a,b),tap(a+1,b),u),mix(tap(a,b+1),tap(a+1,b+1),u),v);
 }
 void flare(F x,F y,F r,V col,F ray=0){
  F R=r*(ray>0?4:1);
  int x0=max(0,int(x-R)),x1=min(w,int(x+R+1)),y0=max(0,int(y-R)),y1=min(h,int(y+R+1));
  for(int i=y0;i<y1;i++)for(int j=x0;j<x1;j++){
    F u=abs(j+.5f-x)/r,v=abs(i+.5f-y)/r,d=u*u+v*v;
    F a=d<1?sq(1-d)/(1+24*d):0;
    if(ray>0)a+=ray*(sq(max(0.f,1-u*.25f))*max(0.f,1-v*17)+sq(max(0.f,1-v*.47f))*max(0.f,1-u*17));
    rgb[i*w+j]+=col*a;
  }
 }
 void shine(const Stage& S){
  for(auto& l:S.lights){
   Pix p=px({l.p,l.col});if(p.x<0||p.y<0||p.x>=w||p.y>=h||p.k<0)continue;
   int i=int(p.y)*w+int(p.x);if(depth[i]>p.k+min(2.f,l.size*.3f)/c.range)continue;
   F r=max(1.5f,l.size*w*p.k/c.sw);flare(p.x,p.y,r,l.col,.13f);
  }
 }
};
struct Env{
 static constexpr int W=3968,H=680;
 vector<V> field;
 void build(){
  field.resize(W*H);
  #pragma omp parallel for schedule(dynamic,8)
  for(int i=0;i<W;i++){
    F x=F(i)/W,xi=x*24;
    auto mountain=[&](F a){F v=0;for(F q=1;q<=64;q*=2)v+=(noise(xi*q*.54f+a,a)-.5f)/powf(q,.84f);return v;};
    F ridge[4]={.505f+mountain(24)*.147f,.542f+mountain(91)*.138f,.613f+mountain(12)*.152f,.67f+mountain(52)*.11f};
    for(int j=0;j<H;j++){
      F y=F(j)/H;
      F n=0;for(F q=1;q<=32;q*=2)n+=(noise(x*28*q,y*19*q)-.45f)/q;
      F g=gauss(y,.55,.19)*(.9f+.23f*sinf(x*32));
      V col=mix(V{.003,.009,.031},V{.041,.105,.209},sm(-.04,.6,y));
      col+=V{.034,.043,.069}*n*sm(.03,.55,y);
      col+=V{.131,.063,.039}*g;
      col+=V{.108,.092,.066}*gauss(y,.46,.11f)*max(0.f,n);
      for(int k=0;k<4;k++){
        F d=y-ridge[k],r=sm(-.0009,.0013,d);
        V land=mix(V{.048,.103,.161},V{.012,.031,.062},k/3.f);
        land+=V{.027,.038,.062}*sm(0,.098,d)*(.88f+.24f*n);
        col=mix(col,land,r*(.86f-.05f*k));
      }
      field[j*W+i]=col;
    }
  }
 }
 V sample(F x,F y)const{
  F fx=clamp(x,0.f,W-2.f),fy=clamp(y,0.f,H-2.f);
  int i=int(fx),j=int(fy);const V* p=field.data()+i+j*W;return mix(mix(p[0],p[1],fx-i),mix(p[W],p[W+1],fx-i),fy-j);
 }
} env;
struct View{
 Raster screen,reflect;int W,H;vector<unsigned char>bytes;
 vector<V> bx,by,light;vector<F> curve;
 void render(const Stage&s,int w,int h){
   W=w;H=h;const auto& c=s.cam; screen.scene=&s;reflect.scene=&s;
   screen.c=c;screen.resize(W,H);
   int Rw=W/2,Rh=H/2;
   reflect.c=c;reflect.resize(Rw,Rh);
   F f=s.f,t=s.sec,zoom=c.zoom;
   F mx=.165f+c.az*.063f-c.target.x*.00015f,my=.202f-.131f*zoom+.004f*sinf(t*.54f);
   F sz=.0402f-.0128f*zoom;
   F sc=1-.137f*zoom,dx=(.5f+c.target.x*.00028f-c.az*.064f)*Env::W-W*.0f;
   for(int i=0;i<H;i++){
     F v=(i+.5f)/H;
     F py=(v*sc+.072f*zoom+.24f*(c.el-.117f))*Env::H;
     for(int j=0;j<W;j++){
       F u=(j+.5f)/W,px=(u-.5f)*1260*sc+dx;
       V sky=env.sample(px,py);
       F x=(u-mx)*1.777778f,y=v-my,d=x*x+y*y;
       F moon=1/(1+46*d);
       sky+=V{.046,.041,.024}*(moon*moon);
       if(d<.021){
        F cut=sq(x+.755f*sz)+sq(y-.146f*sz);
        F shape=(1-sm(sq(sz-.0006),sq(sz+.0004),d))*sm(sq(sz*.987f),sq(sz*1.015f),cut);
        sky+=V{2.38,1.87,1.05}*shape+V{.29,.22,.094}*sq(max(0.f,1-d/.021f))/(1+300*d);
       }
       screen.rgb[i*W+j]=sky;
     }
   }
   for(int i=0;i<170;i++){
    F x=(rnd(i,233)*1.46f-.23f+.061f*c.az-.00022f*c.target.x)*W;
    F y=(rnd(173,i)*.411f+.01f+(.104f-c.el)*.15f)*H;
    if(sq(x/W-mx)*3.16+sq(y/H-my)<.0028f)continue;
    F w=(1+rnd(i,141)*2.8f)*W/1520;
    screen.flare(x,y,w,ivory*((.065+.44*rnd(i,15))*(.7f+.29f*sinf(i+t*.94f))),i%27==0?.31:0);
   }
   for(int i=0;i<Rh;i++)for(int j=0;j<Rw;j++){
    F d=i*1.f/Rh;
    reflect.rgb[i*Rw+j]=mix(V{.042,.088,.135},V{.011,.037,.077},clamp1((d-.54f)*2));
   }
   for(int i=0;i<s.backStart;i++)reflect.draw(s.tris[i],true);
   reflect.lettering(s,true);
   // River. The front of the quay is at z=12.
   auto edge=[&](F x){return screen.px({{x,0,13},{}});};
   auto a=edge(c.target.x-110),b=edge(c.target.x+110);
   F slope=(b.y-a.y)/(b.x-a.x);
   for(int i=H*.344;i<H;i++){
    F v=(i+.5f)/H;
    F z=(v-.47)*238,k=.21f+.91f*sm(.55,1.1,v);
    F c0=cosf(t*.75+z*.7f),c1=sinf(z*1.17f-t*.33f);
    for(int j=0;j<W;j++){
     F d=(i-(a.y+(j-a.x)*slope))/H;
     if(d<-.056f)continue;
     F u=(j+.5f)/W+(.00082f*c.target.x-.24f*c.az);
     F n=(noise(u*27+t*.67f,z*1.78f+t*1.32f)-.5f);
     F n2=(noise(u*66,z*3.52f-t*1.68f)-.5f),n3=noise(u*137-t*.65f,z*6.1f+t*.82f)-.5f;
     F w=(n+.52f*n2+.187f*n3+.071f*c0)*(.31f+.76f*sm(-.012f,.078f,d));
     F du=(n2*.051f+n*.023f+.0028f*c0+.0041f*c1)*k;
     F dv=w*k*(.124f+.214f*d);
     V ref=reflect.sample((j+.5f)/2+du*Rw,(v+dv)*Rh);
     F a0=(.481f-.37f*sm(0,.316f,d))*(.926f+.35f*n3);
     V sky=mix(V{.014,.055,.09},V{.003,.012,.034},sm(0,.34,d));
     F stripe=gauss((j+.5f)/W+du,mx,.029f+.066f*max(d,0.f));
     F glint=sq(max(0.f,.15f+1.65f*n+1.3f*n2+.44f*n3));
     V col=sky*(.85f+.69f*w)+ref*a0+ivory*(glint*stripe*.287f+.005f*glint);
     col+=ice*(.013f*glint);
     screen.rgb[i*W+j]=col;
    }
   }
   for(int i=0;i<s.cityEnd;i++)screen.draw(s.tris[i]);
   // Aerial perspective. Far buildings converge with the mist at their base.
   const F fogGate=c.range/(c.range+21);
   for(int j=0;j<W;j++){
    const F edgeY=a.y+(j-a.x)*slope;
    for(int i=H*.232f;i<H*.86f;i++){
     int k=i*W+j;F r=screen.depth[k];
     if(r<=.01f)continue;
     F dy=(edgeY-i)/H;
     F haze=sm(.14f,.0f,dy)*.33f+.272f+.155f*zoom+.09f*sm(.98f,.42f,r);
     V c0=V{.028,.055,.094}*(.7f+.27f*zoom+.21f*sm(.03f,.20f,dy));
     screen.rgb[k]=mix(screen.rgb[k]*.689f,c0,haze);
    }
   }
   // A small circle of confusion stays on the skyline behind the main row.
   if(zoom>.05f){
    int R=max(1,int(zoom*W*.0013f));
    for(int i=H*.23;i<H*.87;i+=2)for(int j=0;j<W;j+=2){
     int a0=i*W+j,idx=(i/2)*Rw+j/2;
     reflect.rgb[idx]=(screen.rgb[a0]+screen.rgb[a0+1]+screen.rgb[a0+W]+screen.rgb[a0+W+1])*.25f;
    }
    for(int i=H*.288;i<H*.841;i++)for(int j=0;j<W;j++){
     int k=i*W+j;if(screen.depth[k]<=0)continue;
     int x=j/2,y=i/2;
     V m=(reflect.tap(x-R,y)+reflect.tap(x+R,y)+reflect.tap(x,y-R)+reflect.tap(x,y+R)+reflect.tap(x,y)*2.f)/6.f;
     screen.rgb[k]=mix(screen.rgb[k],m,zoom*.78f);
    }
   }
   for(int i=s.cityEnd;i<s.backStart;i++)screen.draw(s.tris[i]);
   screen.lettering(s,false);
   screen.shine(s);post();
 }
 void post(){
   int L=W/4,M=H/4;
   bx.assign(L*M,{});by.resize(L*M);light.resize(L*M);
   for(int i=0;i<M;i++)for(int j=0;j<L;j++){
    V c;
    for(int y=0;y<4;y++)for(int x=0;x<4;x++){
      V a=screen.rgb[(i*4+y)*W+j*4+x];F h=max(a.x,max(a.y,a.z));
      if(h>.55f)c+=a*(.0625f*min(1.f,(h-.55f)*1.78f));
    }
    bx[i*L+j]=c;
   }
   auto blur=[&](int r){
    for(int i=0;i<M;i++){
     V s;for(int j=-r;j<=r;j++)s+=bx[i*L+max(j,0)];
     for(int j=0;j<L;j++){by[i*L+j]=s*(1.f/(2*r+1));s+=bx[i*L+min(j+1+r,L-1)]-bx[i*L+max(j-r,0)];}
    }
    for(int j=0;j<L;j++){
     V s;for(int i=-r;i<=r;i++)s+=by[max(i,0)*L+j];
     for(int i=0;i<M;i++){bx[i*L+j]=s*(1.f/(2*r+1));s+=by[min(i+1+r,M-1)*L+j]-by[max(i-r,0)*L+j];}
    }
   };
   int u=max(1,W/1540);blur(u);blur(u);light=bx;
   blur(max(2,W/368));blur(max(3,W/335));for(int i=0;i<L*M;i++)light[i]=light[i]*.182f+bx[i]*.20f;
   blur(max(3,W/112));blur(max(3,W/112));for(int i=0;i<L*M;i++)light[i]+=bx[i]*.131f;
   bytes.resize(W*H*3);
   if(curve.empty()){curve.resize(65536);for(int i=0;i<65536;i++){F x=i/8192.f;curve[i]=254.86f*powf(1-expf(-1.13f*x),.5135f);}}
   for(int i=0;i<H;i++){
    F y=clamp((i-1.5f)*.25f,0.f,M-1.001f);int k=int(y);
    for(int j=0;j<W;j++){
     F x=clamp((j-1.5f)*.25f,0.f,L-1.001f);int l=int(x);
     V *p=light.data()+k*L+l;
     V add=mix(mix(p[0],p[1],x-l),mix(p[L],p[L+1],x-l),y-k);
     int idx=i*W+j;
     V c=(screen.rgb[idx]+add)*(1.05f-.64f*(sq(i*1.f/H-.5f)+sq(j*1.f/W-.5f)));
     F grain=rnd(j,i)*1.38f-.19f;
     auto conv=[&](F v)->unsigned char{return (unsigned char)clamp(curve[clamp((int)(8192*v),0,65535)]+grain,0.f,255.f);};
     bytes[idx*3]=conv(c.x);bytes[idx*3+1]=conv(c.y);bytes[idx*3+2]=conv(c.z);
    }
   }
 }
};
