#pragma once
#include "base.h"
// A seamless field of floor plates and window bays. Unit spacing is shared across
// the crown, opaque support walls and the edge of every final letter.
struct Cladding {
 static const int D=2048;
 array<vector<V>,6> levels;
 void build(){
   auto &A=levels[0];A.resize(D*D);
   #pragma omp parallel for schedule(dynamic,8)
   for(int y=0;y<D;y++){
     F v=(y+.5f)/32;int floor=int(v);v-=floor;
     for(int x=0;x<D;x++){
      F u=(x+.5f)/16;int bay=int(u);u-=bay;
      int pair=bay/3;
      F g=rnd(823+bay,floor),e=rnd(423+pair,floor),section=rnd(721+bay/6,floor),f=rnd(864+bay,327);
      F heat=g*.32f+e*.34f+section*.34f;
      F shift=.083f*cosf(bay*1.78f);
      V pane=mix(V{.019,.044,.094},V{.057,.135,.254},.33f*f+.42f*e+.25f*g+shift);
      pane*=.5f+.44f*v+.19f*g;
      if(heat>.681f||g>.935f&&e>.51f){
        F power=(.33f+.64f*rnd(811+pair,floor))*(.66f+g*.46f);
        V on=rnd(14+pair,floor)>.42f?V{1,.62,.28}:V{.43,.72,.97};
        pane+=on*(power*(.34f+.47f*v+.12f*g));
        if(fmodf(v*8,1.f)<.2f&&e>.812f)pane*=.65f;
        if(u<.18f&&v<.57f&&g>.636f)pane*=.34f;
        if(v>.67f&&v<.73f)pane+=on*.22f;
      }
      if(y>0 && floor%12<=2&&v>.18f&&v<.29f&&f>.31f)pane+=ice*.14f;
      if(heat<.272f)pane*=.44f;
      if(v<.21f||v>.902f)pane=V{.012,.025,.051}*(.65f+.55f*f);
      if(v<.052f)pane=V{.071,.132,.199}*(.67f+f*.51f);
      if(u<.088f)pane=V{.015,.027,.044};
      if(u>.903f)pane=V{.108,.2,.29}*(.37f+f*.64f);
      if(bay%5==0&&u<.22f)pane=V{.113,.187,.242};
      if(floor%9==2&&v<.13f)pane=V{.263,.351,.433}*(.54f+.46f*f);
      if(floor%15==3&&v>.12f&&v<.194f&&bay%13!=3)pane=ivory*(.35f+.26f*f);
      A[y*D+x]=pane;
     }
   }
   for(int l=1;l<=5;l++){int n=D>>l;auto &A=levels[l-1],&B=levels[l];B.resize(n*n);for(int j=0;j<n;j++)for(int i=0;i<n;i++){int k=2*i+4*j*n;B[j*n+i]=(A[k]+A[k+1]+A[k+2*n]+A[k+2*n+1])*.25f;}}
 }
 V fetch(int L,F u,F v)const{
   int m=(D>>L)-1;F ratio=1.f/(1<<L);
   F x=u*ratio-.5f,y=v*ratio-.5f;int a=floorf(x),b=floorf(y);
   F g=x-a,h=y-b;int i=a&m,j=(a+1)&m,k=(b&m)*(m+1),l=((b+1)&m)*(m+1);
   const auto &A=levels[L];return mix(mix(A[k+i],A[k+j],g),mix(A[l+i],A[l+j],g),h);
 }
 V color(const Skin&m,F x,F y,F lod)const{
   F u=(x+512.f)*15.23f+((m.seed*37)&127)*16;
   F v=(y-2.58f)*15.69f+((m.seed*11)&63)*32;
   int L=clamp(int(lod),0,4);
   V grid=fetch(L,u,v);
   if(lod>.04f)grid=mix(grid,fetch(L+1,u,v),lod-L);
   F s=x*.079f-y*.028f+m.shift;
   F spec=.77f/(1+22*sq(s-1.8f))+.42f/(1+83*sq(s+1.37f));
   V c=grid*(m.facet*(.603f+.52f*clamp1(y*.015f)))+V{.063,.129,.175}*(spec*m.facet);
   F cold=.44f/(1+sq(.94f*s-.25f))+.42f/(1+sq(2*s+5));
   V dark=mix(V{.004,.012,.024},V{.020,.076,.129},cold+.107f*clamp1(y*.012f));
   if(m.seed>0){
    const int set=(m.seed/3)%4;
    V tint=set==1?V{.69,.93,1.13}:set==2?V{1.135,1.036,.96}:set==3?V{.9,1.09,1.025}:V{.91,.96,1.068};
    c=c*tint;
   }
   if(m.seed>=2000){
    // Preserve a little of the original material on the moving surface.
    // The trace becomes a cool, nearly hollow shell as the stroke settles.
    int n=m.seed-2000;
    F a=sm(.36f,.95f,m.amount), l=m.facet*(.13f+.20f*spec+.052f*cold);
    V dye=c;
    if(n==0)dye=V{1.0,.494,.104}*(l*(.82f+.27f*cosf(2.025f*y)))+c*.13f;
    if(n==1)dye=V{.69,.496,.32}*(l*(1+.16f*cosf(1.72f*x)))+c*.26f;
    if(n==2)dye=V{.309,.69,.936}*(l*(.94f+.28f*cosf(.42f*x+.92f*y)))+c*.13f;
    if(n==4||n==6){
      F roof=sm(23.f,34.f,y);
      if(n==6)roof=sm(.1f,.69f,cosf(.682f*y+2.1f));
      dye=mix(V{.91,.148,.048},n==4?V{.12,.46,1.1}:V{.048,.65,.55},roof)*(l*(.8f+.245f*cosf(3.15f*x)))+c*.17f;
    }
    if(n==5)dye=V{.42,.73,.95}*(l*.94f)+c*.18f;
    if(n==7)dye=V{.104,.68,1}*(l*(1+.35f*cosf(1.55f*y-.88f*x)))+c*.14f;
    if(n!=3)c=mix(dark*m.facet,dye,.36f+.64f*a);
   }
   return mix(dark*m.facet,c,m.amount)*m.gain;
 }
} glassMap;
