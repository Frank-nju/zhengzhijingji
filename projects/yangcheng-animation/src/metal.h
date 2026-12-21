#pragma once
#include "base.h"
// 建筑的屋脊与岸线各自挤出。截面由正面、倒角、嵌条和折返侧面组成。
void Stage::wire(const Line& line,F radius,F dep,F shine,F pct,F lit,F id){
 if(line.size()<2||radius<.003f)return;
 Line a;
 for(V p:line)if(a.empty()||len(p-a.back())>.026f)a.push_back(p);
 if(a.size()<2)return;
 bool shut=len(a.front()-a.back())<.0005f;
 const int N=12;
 array<F,N> sx={-1,-1,-1,-.967f,-.705f,.705f,.967f,1,1,1,1,-1};
 array<F,N> sz={-1,-.846f,-.793f,-.083f,0,0,-.083f,-.793f,-.846f,-1,-1,-1};
 array<V,N> prev,prc;
 V Z={0,0,1};
 for(int j=0;j<(int)a.size();j++){
   V p=a[j],b=unit(p-a[max(j-1,0)]),c=unit(a[min(j+1,(int)a.size()-1)]-p);
   if(j==0)b=shut?unit(p-a[a.size()-2]):c;
   if(j==(int)a.size()-1)c=shut?unit(a[1]-p):b;
   V dir=unit(b+c);if(len(dir)<.1f)dir=b;
   V lat=unit(cross(dir,Z));if(len(lat)<.01f)lat={1,0,0};
   F m=clamp(1.f/max(.25f,abs(dot(lat,unit(cross(c,Z))))),1.f,1.84f);
   F spec=.43f+.57f*sq(cosf(lat.x*3.97f+lat.y*1.03f+cam.az*2.1f));
   F light=clamp1(.50f+lat.y*.39f-lat.x*.33f);
   F streak=gauss(p.y+.15f*(p.x-cam.track),-6+98*sm(.22f,.86f,pct),7.1f);
   F heat=sm(.04f,.76f,pct+.12f-p.y*.0027f);
   F dawn=sm(7.3f,49.f,p.y+.61f*(p.x-cam.track)*cam.zoom);
   V silver=mix(V{.54,.96,1.08},V{1.16,.69,.278},.28f+.72f*dawn);
   F gleam=.047f+.35f*gauss(p.x+.54f*p.y-cam.track, -39.f+108*sm(.44f,1.17f,pct),9.8f);
   V cap=mix(V{.45,.865,1.16},mix(silver,ivory,.34f),sm(.15f,.78f,heat))+ivory*gleam;
   V rim=cap*(shine*(.76f+.30f*spec)) + V{1,.79,.42}*(streak*lit*.96f);
   V high=cap*(shine*.96f+.71f*spec*lit);
   V back=mix(slate,brass,.39f)*shine;
   V wall=V{.041,.103,.169}*shine;
   V side1=mix(wall,brass*shine,light*.58f*heat);
   V side2=mix(wall,brass*shine,(1-light)*.58f*heat);
   array<V,N> pc={back,high*.68f,side1,high*(.29f+.99f*light),rim,high*(1.28f-light),side2,high*.68f,back,back,back,back};
   array<V,N> pos;
   for(int k=0;k<N;k++)pos[k]=p+lat*(m*radius*(.982f+.144f*light-.062f*spec)*sx[k])+Z*(sz[k]*dep);
   if(j){
    for(int k=0;k<9;k++)q4(prev[k],pos[k],pos[k+1],prev[k+1],prc[k],pc[k],pc[k],prc[k]);
    quad(prev[9],pos[9],pos[0],prev[0],wall*.53f);
   }
   if(!shut&&(j==0||j==int(a.size())-1)){
    for(int k=1;k<9;k++)tri(pos[0],pos[k],pos[k+1],rim*.84f);
   }
   prev=pos;prc=pc;
 }
}
// Extrude a set of closed contours. An even-odd scanline preserves open bays.
void Stage::skinPanel(const vector<Line>& paths,const vector<Line>& uv,F dep,int mat,int side){
 vector<F> cuts;
 for(const auto&l:paths)for(auto p:l)cuts.push_back(p.y);
 sort(cuts.begin(),cuts.end());cuts.erase(unique(cuts.begin(),cuts.end()),cuts.end());
 const V D={0,0,-dep};
 for(int k=1;k<int(cuts.size());k++){
  F lo=cuts[k-1],hi=cuts[k]; if(hi-lo<.0002f)continue;
  F m=(lo+hi)*.5f;vector<pair<Vert,Vert>> U;
  int n=-1;
  for(const auto& l:paths){
   const auto& tex=uv[++n];
   for(int j=0;j<int(l.size());j++){
    int j2=(j+1)%l.size();
    V a=l[j],b=l[j2];
    if((a.y<=m)==(b.y<=m))continue;
    auto at=[&](F y){F t=(y-a.y)/(b.y-a.y);return Vert{mix(a,b,t),mix(tex[j],tex[j2],t)};};
    U.push_back({at(lo),at(hi)});
   }
  }
  sort(U.begin(),U.end(),[](auto a,auto b){return a.first.p.x+a.second.p.x<b.first.p.x+b.second.p.x;});
  for(int j=0;j+1<int(U.size());j+=2){
   Vert a=U[j].first,b=U[j+1].first,c=U[j+1].second,d=U[j].second;
   tris.push_back({a,b,c,mat});tris.push_back({a,c,d,mat});
   quad(a.p+D,b.p+D,c.p+D,d.p+D,deep*.54f);
  }
 }
 for(auto&l:paths)for(int j=0;j<int(l.size());j++){
   V a=l[j],b=l[(j+1)%l.size()];
   if(abs(a.y-b.y)>.48f*abs(a.x-b.x))glass(a,b,b+D,a+D,side,1);
   else quad(a,b,b+D,a+D,V{.034,.075,.122}*skins[mat].gain);
 }
}
