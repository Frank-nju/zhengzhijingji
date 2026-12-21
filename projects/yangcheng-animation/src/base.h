#pragma once
#include <bits/stdc++.h>
#include <omp.h>
using namespace std;
using F=float;
const F pi=3.14159265358979f,ta=pi*2;
inline F clamp1(F x){return max(0.f,min(1.f,x));}
template<typename T> inline T mix(T a,T b,F k){return a+(b-a)*k;}
inline F sm(F a,F b,F x){F t=clamp1((x-a)/(b-a));return t*t*(3-2*t);}
inline F ease(F a,F b,F x){F t=clamp1((x-a)/(b-a));return t*t*t*(10+t*(6*t-15));}
inline F sq(F a){return a*a;}
inline F gauss(F x,F a,F w){F u=(x-a)/w;return fabsf(u)>4?0:expf(-u*u);}
inline unsigned hash1(unsigned h){h^=h>>16;h*=0x7feb352d;h^=h>>15;h*=0x846ca68b;return h^(h>>16);}
inline F rnd(int a,int b=0){return (hash1(unsigned(a)*48611u+unsigned(b)*98711u)&0xffffff)/16777216.f;}
inline F noise(F x,F y){
 int a=floorf(x),b=floorf(y);F s=sm(0,1,x-a),t=sm(0,1,y-b);
 return mix(mix(rnd(a,b),rnd(a+1,b),s),mix(rnd(a,b+1),rnd(a+1,b+1),s),t);
}
struct V{
 F x=0,y=0,z=0;
 V()=default;V(F X,F Y,F Z=0):x(X),y(Y),z(Z){}
 inline V operator+(V b)const{return{x+b.x,y+b.y,z+b.z};}
 inline V operator-(V b)const{return{x-b.x,y-b.y,z-b.z};}
 inline V operator*(F k)const{return{x*k,y*k,z*k};}
 inline V operator*(V b)const{return{x*b.x,y*b.y,z*b.z};}
 inline V operator/(F k)const{return *this*(1/k);}
 inline V& operator+=(V b){x+=b.x;y+=b.y;z+=b.z;return *this;}
 inline V& operator*=(F u){x*=u;y*=u;z*=u;return *this;}
 inline V operator-()const{return{-x,-y,-z};}
};
inline F dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline F len(V a){return sqrtf(dot(a,a));}
inline V unit(V a){return a*(1/sqrtf(max(1e-14f,dot(a,a))));}
inline V rotY(V a,F t){F s=sinf(t),c=cosf(t);return {c*a.x+s*a.z,a.y,c*a.z-s*a.x};}
inline V rotZ(V a,F t){F s=sinf(t),c=cosf(t);return {c*a.x-s*a.y,s*a.x+c*a.y,a.z};}
inline V rotX(V a,F t){F s=sinf(t),c=cosf(t);return {a.x,c*a.y-s*a.z,s*a.y+c*a.z};}
using Line=vector<V>;
struct Letter{F t=0;};
using Group=array<Letter,8>;
struct Tracks{
 int n;F beat[8],x[8];
 array<vector<Line>,8> glyph;
 void load(){
  ifstream f("cache/blocks.bin",ios::binary);
  if(!f)throw runtime_error("run node src/vector.cjs");
  auto rd=[&](){F p;f.read((char*)&p,4);if(!f)throw runtime_error("tracks");return p;};
  n=rd();for(F*p:{beat,x})for(int i=0;i<8;i++)p[i]=rd();
  for(auto &g:glyph){g.resize((int)rd());for(auto &l:g){l.resize((int)rd());for(auto &p:l){p.x=rd();p.y=rd();}}}
 }
} Q;
const V ice={.39f,.72f,.96f},gold={1,.56f,.209f},ivory={1,.825f,.51f},brass={.55f,.235f,.066f},slate={.035f,.11f,.182f},deep={.008f,.026f,.061f},blue={.08f,.41f,.65f},night={.008f,.019f,.046f};
struct Camera{
 V target,eye,right,up,view;F range,focus,az,el,sw,zoom,release,track;
 void aim(F tx,F ty,F tz,F width,F a,F e,F optical){
  sw=width;target={tx,ty,tz};az=a;el=e;view={sinf(a)*cosf(e),sinf(e),cosf(a)*cosf(e)};
  right={cosf(a),0,-sinf(a)};up=cross(view,right);focus=optical;range=optical*sw;eye=target+view*range;
 }
 void set(F f){
  F push=ease(32,150,f),out=ease(1099,1226,f);
  release=out;zoom=push*(1-out);
  F v=Q.x[0]-4*(1-sm(93,160,f));
  for(int n=0;n<7;n++){
   F l=Q.beat[n],r=Q.beat[n+1],d=r-l;
   F coast=ease(l-.48f*d,r+.48f*d,f);
   F run=ease(l+.238f*d,r-.204f*d,f);
   v+=(Q.x[n+1]-Q.x[n])*(.46f*coast+.54f*run);
  }
  F emphasis=sm(841,903,f)*(1-sm(972,1029,f));
  v+=5*sm(1046,1127,f);
  track=v;
  F widthWide=768-24*ease(0,100,f)-18*out;
  F close=188.0f+14.f*gauss(f,539,88)+4.8f*cosf((f-81)*.02465f)-5.3f*emphasis;
  F width=mix(widthWide,close,zoom);
  F guiding=1-(1-zoom)*width/widthWide;
  F yaw=-.079f-.187f*ease(0,114,f);
  yaw=mix(yaw,-.276f*cosf((f-114)*.0133f)-.042f*sinf(f*.038f),sm(70,189,f));
  yaw=mix(yaw,-.383f+.408f*ease(848,964,f),sm(762,888,f)*(1-sm(966,1075,f)));
  yaw*=1-sm(1088,1261,f);
  F el=mix(.112f,.072f,zoom)+zoom*.029f*cosf((f-117)/81)-.038f*out;
  F cy=mix(56.f,42.52f-5.33f*gauss(f,380,51)-4.2f*gauss(f,645,51)+4.42f*gauss(f,520,42),zoom)+5.2f*out+zoom*.85f*sinf(f/106);
  aim(v*guiding,cy,-2.7f,width,yaw,el,1.53f-.253f*zoom);
 }
};
struct Skin {
 F amount,gain,facet,shift;int seed;
};
struct Vert{V p,c;};
struct Tri{Vert a,b,c;int material=-1;F alpha=1;};
struct Spark{V p,col;F size;};
struct Obj{int from;string name;};
struct Capture{Line stone,ink; F delay,bow;};
struct Stage{
 array<vector<Capture>,8> capture;bool mute=false;
 int seals[8]={};
 Camera cam;float f,sec,appear;int fr;vector<Tri> tris;vector<Spark> lights;vector<Obj> groups;int cityEnd=0;
 Group local,*g;bool exporting=false;
 vector<Skin> skins;int backStart=0,backEnd=0;
 int skin(F amount,F gain,F facet,F shift,int id){
  skins.push_back({amount,gain,facet,shift,id});return skins.size()-1;
 }
 void glass(V a,V b,V c,V d,int mat,F side=0){
  auto row=[&](V p){return V{side?p.z:p.x,p.y,0};};
  tris.push_back({{a,row(a)},{b,row(b)},{c,row(c)},mat});
  tris.push_back({{a,row(a)},{c,row(c)},{d,row(d)},mat});
 }
 F time(int i)const{return (f-Q.beat[i]+37.f)/87.f;}
 F aimAt(int i)const{return sm(-.67f,.05f,time(i))*(1-sm(1.f,1.54f,time(i)));}
 F soft(int i)const{return 1-.42f*cam.zoom*(1-aimAt(i));}
 void set(int i,bool ex=false){f=fr=i;sec=f/60;cam.set(f);g=&local;for(int n=0;n<8;n++)local[n].t=time(n);exporting=ex;appear=.64f+.36f*ease(0,55,f);for(auto& r:capture)r.clear();skins.clear();tris.clear();lights.clear();groups.clear();tris.reserve(95000);}
 void group(string s){groups.push_back({(int)tris.size(),s});}
 bool visible(F x,F radius=60){return exporting||abs(x-cam.target.x)<cam.sw*.62f+radius;}
 void tri(V a,V b,V c,V col){tris.push_back({{a,col},{b,col},{c,col}});}
 void quad(V a,V b,V c,V d,V col){tri(a,b,c,col);tri(a,c,d,col);}
 void q4(V a,V b,V c,V d,V u,V v,V w,V x){tris.push_back({{a,u},{b,v},{c,w}});tris.push_back({{a,u},{c,w},{d,x}});}
 void grad(V a,V b,V c,V d,V l,V h){q4(a,b,c,d,l,l,h,h);}
 void spark(V a,V c,F w){lights.push_back({a,c,w});}
 void box(V lo,V hi,V c){
   V a={lo.x,lo.y,hi.z},b={hi.x,lo.y,hi.z},e={hi.x,lo.y,lo.z},d=lo,u={0,hi.y-lo.y,0};
   grad(a,b,b+u,a+u,c*.72f,c);quad(b,e,e+u,b+u,c*.46f);quad(e,d,d+u,e+u,c*.7f);quad(d,a,a+u,d+u,c*1.27f);quad(a+u,b+u,e+u,d+u,c*1.95f);
 }
 void rod(V a,V b,F r,V c,int steps=5){
  if(!(r>.001f))return;
  V v=unit(b-a);V x=unit(cross(v,abs(v.z)<.92?V{0,0,1}:V{1,0,0}))*r,y=cross(v,x),p=x;
  for(int j=1;j<=steps;j++){F u=j*(ta/steps);V q=x*cosf(u)+y*sinf(u);F m=clamp1(dot((p+q)/r,V{-.22,.4,.27}));quad(a+p,b+p,b+q,a+q,c*(.55f+.87f*m));p=q;}
 }
 void tubes(const Line&L,F r,V col,int steps=5){
  for(int i=1;i<(int)L.size();i++)rod(L[i-1],L[i],r,col,steps);
 }
 void ring(V o,F r,F w,V c,int N=96){
  V a=o+V{r,0,0};for(int i=1;i<=N;i++){F t=ta*i/N;V b=o+V{r*cosf(t),r*sinf(t),0};rod(a,b,w,c);a=b;}
 }
 void draw();
 void waterfront();
 void distant();
 void support(int n);
 void canton();
 void shape(int n);
 void wire(const Line& L,F radius,F dep,F shine,F pct,F lit,F id);
 void skinPanel(const vector<Line>& loops,const vector<Line>& uv,F dep,int mat,int side);
};
