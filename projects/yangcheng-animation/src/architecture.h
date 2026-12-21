#pragma once
#include "metal.h"
// Geometry is expressed locally in X (along the quay), Y (height), Z (toward camera).
struct Landmark {
 Stage&s;int n;F x,t,alpha,light;V dx;bool on;
 V sun={1.6,.914,.347},warm={.88,.444,.162},cool={.32,.74,1.1},cloud={.62,.74,.88},brick={.42,.053,.021},sea={.016,.143,.136};
 Landmark(Stage&scene,int i):s(scene),n(i),x(Q.x[i]),t(s.time(i)),dx{x,0,0}{
   alpha=1-sm(.27f,.881f,t);on=alpha>.0001f;
   light=(.82f+.19f*s.appear)*(.56f+.44f*s.soft(i))*(1-.56f*sm(.14f,.77f,t));
 }
 void quad(V a,V b,V c,V d,V color){s.quad(a+dx,b+dx,c+dx,d+dx,color*light);}
 void tri(V a,V b,V c,V color){s.tri(a+dx,b+dx,c+dx,color*light);}
 void pane(F l,F b,F r,F h,F z,V c,V c2){s.grad({x+l,b,z},{x+r,b,z},{x+r,h,z},{x+l,h,z},c*light,c2*light);}
 void slab(F l,F b,F r,F h,F z,F d,V c){s.box({x+l,b,z-d},{x+r,h,z},c*light);}
 void bar(V a,V b,F w,V col,int k=4){s.rod(a+dx,b+dx,w,col*light,k);}
 void cord(Line a,F w,V col,int k=4){for(int i=1;i<a.size();i++)bar(a[i-1],a[i],w,col,k);}
 void dotlight(V a,V col,F w){s.spark(a+dx,col*(light*alpha),w);}
 void disk(V p,F rad,V col,int seg=32){
   for(int i=0;i<seg;i++){F a=ta*i/seg,b=ta*(i+1)/seg;tri(p,p+V{rad*cosf(a),rad*sinf(a)},p+V{rad*cosf(b),rad*sinf(b)},col);}
 }
 void boxLine(F u,F b,F v,F h,F z,F w,V c){
   cord({{u,b,z},{u,h,z},{v,h,z},{v,b,z},{u,b,z}},w,c);
 }
 void seat(F w,F h,F z,V color){
   slab(-w,2.54,w,h,z,18,color*.51f);
   pane(-w,h-.44f,w,h-.22f,z+.04f,sun*.38f,sun*.88f);
   for(int i=-w+1;i<w;i+=3){
    V c=sun*(.1f+.47f*rnd(811,i));
    pane(i,2.8f,i+1.94f,h-.75f,z+.06f,c,c*.31f);
   }
 }
 void needle(F X,F Y,F z,F h){bar({X,Y,z},{X,Y+h,z},.101,ivory);dotlight({X,Y+h,z},sun*1.6,2.1);}
 Line rect(F l,F b,F r,F h,F z){return {{l,h,z},{r,h,z},{r,b,z},{l,b,z}};}
 Line arc(V c,F r,F a,F b,int k=32){
  Line q;for(int i=0;i<=k;i++){F f=mix(a,b,F(i)/k)*pi/180;q.push_back(c+V{r*cosf(f),r*sinf(f)});}return q;
 }
 Line slice(V c,F a,F b,F ro,F ri){
  auto l=arc(c,ro,a,b),m=arc(c,ri,b,a);l.insert(l.end(),m.begin(),m.end());return l;
 }
 void trace(int j,Line guide,F delay,F curl=0);
 void coin();void customs();void opera();void towers();void hall();void bridge();void fortress();void sails();
 void tileRoof(F y,F w,F z,F ht,F top,F back,V tile,F sweep,int count);
 void archWindow(F C,F y,F w,F h,F z,V trim,int id);
};
#include "west.h"
#include "opera.h"
#include "axis.h"
#include "east.h"
