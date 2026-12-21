#pragma once
#include "lettering.h"
Line fraction(const Line&a,F end){
 if(end>=.999999f)return a;
 F d=0;for(int i=1;i<int(a.size());i++)d+=len(a[i]-a[i-1]);
 Line r={a.front()};d*=end;
 for(int i=1;i<int(a.size());i++){
  F l=len(a[i]-a[i-1]);if(l<.0001f)continue;
  if(d<l){r.push_back(mix(a[i-1],a[i],d/l));break;}
  r.push_back(a[i]);d-=l;
 }
 return r;
}
void Stage::shape(int n){
 const F t=time(n);if(t<=0||mute)return;
 F bright=soft(n);vector<Line> settled,uv;
 F latch=sm(.352f,.702f,t);
 int id=-1;
 for(auto&r:capture[n]){
   ++id;const F u=t-r.delay; if(u<=0)continue;
   F trail=sm(.00f,.29f,u),deform=sm(.00f,.85f,u),flick=gauss(u,.615f,.215f);
   F w=.106f+.502f*sm(.067f,.876f,u)+.081f*flick;
   F depth=.24f+4.88f*sm(.217f,.86f,u);
   F shine=bright*(.73f+.61f*sm(.026f,.701f,u)+.32f*flick);
   Line L;F size=r.ink.size();
   for(int k=0;k<int(size);k++){
    V a=r.stone[k],b=r.ink[k];V D=b-a;
    F x0=(a.x-Q.x[n])*.0158f;
    F wave=.135f*(.5f+x0)+.058f*(.5f-a.y/86.f)+.031f*sinf(ta*k/size);
    if(n==6)wave=.17f*(a.x-Q.x[n]+29)/58.f;
    if(n==4)wave=.116f*fabsf(x0)+.049f*a.y/72;
    F q=sm(.047f+wave,.798f+wave*.42f,u);
    F bend=4*q*(1-q);
    V p=a+D*q+V{-D.y,D.x,0}*(r.bow*bend);
    p.z+=bend*(4.0f+.65f*x0+1.26f*rnd(n+97,id)+.021f*a.y);
    L.push_back(p);
   }
   if(latch>.001f){
     Line f=L;Line tex;int pen=0;
     for(auto&v:f){v.z-=.275f;tex.push_back(mix(r.stone[pen++],v,.13f+.87f*sm(.35f,.995f,u)));}
     uv.push_back(move(tex));
     settled.push_back(move(f));
   }
   L.push_back(L.front());Line edge=fraction(L,trail);
   if(edge.size()>1){
    wire(edge,w,depth,shine,u,flick,id);
    if(trail<.99999f)spark(edge.back()+V{0,0,.47f},ivory*(2.24f*sinf(pi*trail)),2.11f);
   }
   if(u>.24f&&u<1.04f){
     F pos=sm(.245f,1.04f,u)*size;int k=min((int)pos,int(size)-1);V tip=mix(L[k],L[k+1],pos-k);
     spark(tip+V{0,0,.33},ivory*(1.61f*gauss(u,.64f,.188f)),3.34f);
   }
 }
 if(latch>.001f&&!settled.empty()){
  F power=.56f+.44f*bright;
  F glassTime=sm(.42f,.99f,t);
  int a=skin(.97f-.596f*glassTime,power,1,-.079f*Q.x[n]+cam.az*2.76f+.55f,2000+n);
  int b=skin(.78f,power,.69f,cam.az*2.54f-.17f,2000+n);
  auto st=tris.size();skinPanel(settled,uv,.23f+4.58f*sm(.318f,.94f,t),a,b);
  for(auto k=st;k<tris.size();k++)tris[k].alpha=latch*.94f;
 }
}
