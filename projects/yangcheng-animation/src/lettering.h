#pragma once
#include "architecture.h"
// The two closed polylines can have different sampling and winding. Align their
// arclengths, then include the union of their native corners in the moving mesh.
struct Perimeter {
 Line a;vector<F>d;F total=0;F winding=0;
 Perimeter(Line q):a(q){
  for(int j=0;j<int(a.size());j++){
   V p=a[j],r=a[(j+1)%a.size()];
   d.push_back(total);total+=len(p-r);winding+=cross(p,r).z;
  }
  for(F& v:d)v/=total;
  a.push_back(a[0]);d.push_back(1.f);
 }
 V at(F u)const{u-=floorf(u);int k=upper_bound(d.begin(),d.end(),u)-d.begin()-1; k=clamp(k,0,(int)d.size()-2);return mix(a[k],a[k+1],(u-d[k])/max(.0000001f,d[k+1]-d[k]));}
};
// Fitted offsets for the 40 stroke outlines. Phase unit = 1/160 perimeter.
static const int slide[8][12]={
{0,0,4,0,0,0,0,0,0,0,0,0,},
{6,0,0,5,1,0,0,0,0,0,0,0,},
{-9,0,5,0,-1,0,-5,0,0,1,0,0,},
{0,4,-4,0,0,0,0,0,0,0,0,0,},
{0,0,1,0,0,0,0,0,0,0,0,0,},
{10,3,-5,0,0,0,0,0,0,0,0,0,},
{2,0,0,0,0,0,0,0,0,0,0,0,},
{0,1,0,0,5,0,0,1,0,0,0,0,},
};
static const F adjust[8][12]={
{0,-0.035,-0.16,0,0,0,0,0,0,0,0,0,},
{0.07,0.035,0,-0.07,0,-0.035,0,0,0,0,0,0,},
{-0.07,0,0,0,0.16,0,-0.07,-0.11,0,-0.07,0,0,},
{0,-0.16,-0.035,0,0,0,0,0,0,0,0,0,},
{-0.035,0,0,0,0,0,0,0,0,0,0,0,},
{-0.035,0.11,-0.07,0,0,0,0,0,0,0,0,0,},
{0.07,0,0,0,0,0,0,0,0,0,0,0,},
{0,0,0,0,0.035,0.11,0,-0.035,0,0,0,0,},
};
void Landmark::trace(int j,Line guide,F delay,F curl){
 if(t<=0||s.mute)return;
 auto &row=s.capture[n]; if(row.size()<=j)row.resize(j+1);
 auto& c=row[j]; c.delay=delay;c.bow=curl;
 Line target=Q.glyph[n].at(j);
 for(V& v:target){
   F X=v.x,Y=v.y;
   F stretch[]={1.064f,1.094f,1.12f,1,.99f+0.145f,1.115f,1.015f,1.033f};
   v.x*=stretch[n];
   if(n==0)v.y=5.f+.917f*(Y-5);
   if(n==1)v.y=5.f+.927f*(Y-5);
   if(n==2){v.y=4.5f+.87f*(Y-4.5f)+.059f*(X+10.f);v.x+=.044f*(Y-40.f);}
   if(n==3)v.y+=sm(26,78,Y)*3;
   if(n==4)v.y=4.f+.88f*(Y-4)+.005f*X*X*sm(10,36,Y);
   if(n==5)v.y=4.f+.946f*(Y-4);
   if(n==6)v.y=4.f+.924f*(Y-4)+1.9f*sm(16.f,27.f,abs(X));
   if(n==7)v.x+=.021f*(Y-46.f);
   v.z=3.81f+.57f*sinf(.07f*X+n)+.55f*cosf(.064f*Y+.45f*n);
 }
 Perimeter G(guide),L(target);
 F orient=G.winding*L.winding>0?1:-1,phase=0,score=1e18f;
 for(int i=0;i<80;i++){
  F h=i/80.f,sum=0;
  for(int k=0;k<36;k++){
   F u=k/36.f;V d=G.at(h+orient*u)-L.at(u);sum+=sq(d.x)+sq(d.y);
  }
  if(sum<score){score=sum;phase=h;}
 }
 phase+=slide[n][j]/160.f;c.bow+=adjust[n][j];
 vector<F> cuts(L.d.begin(),L.d.end()-1);
 for(F v:G.d){F u=(v-phase)*orient;cuts.push_back(u-floorf(u));}
 sort(cuts.begin(),cuts.end());F last=-1;
 for(F u:cuts){
   if(u-last<.00025f||u>.99983f)continue;
   last=u;
   c.stone.push_back(G.at(phase+orient*u)+dx);c.ink.push_back(L.at(u)+dx);
 }
}
void Stage::support(int n){
 Landmark site(*this,n);int a=tris.size();
 switch(n){
 case 0:site.coin();break;case 1:site.customs();break;case 2:site.opera();break;case 3:site.towers();break;
 case 4:site.hall();break;case 5:site.bridge();break;case 6:site.fortress();break;case 7:site.sails();break;
 }
 for(int k=a;k<int(tris.size());k++)tris[k].alpha=site.alpha;
}
