#pragma once
// Liede Bridge. The two leaves frame the light in the shell-shaped pylon.
void Landmark::bridge(){
 F main=6.1f,Y=14.31f;
 auto rope=[&](int k,F u,int layer){
  F x=main+(k>0?36.1f:-47.63f)*u;
  return V{x,19.31f+45.6f*sq(1-u),layer?-6.23f:3.65f};
 };
 auto shell=[&](int k,F u,F thick,int side){
  F a=powf(max(0.f,sinf(u*pi)),.86f);
  F x=main+k*(1.78f+a*(2.98f+4.84f*u)+thick*(2.21f+2.67f*a)-1.73f*u);
  return V{x,Y-1.67f+57.8f*u,side?-5.84f:3.08f};
 };
 if(on){
  V cable={.42,.875,1.27},w={.35,.59,.8},bronze{.59,.327,.164};
  // The river is visible between the deck, piers and shore.
  for(F p:{-38.69f,main,36.13f}){
   F w=p==main?5.6f:2.19f;
   slab(p-w,2.53,p+w,5,4.88,11.7,slate*1.4);
   slab(p-w*.61,5,p+w*.61,Y-2.4f,3.61f,9.44,cloud*.58);
   for(int k:{-1,1})bar({p+k*w*.51f,5,3.81f},{p+k*w*.98f,Y-2,3.81f},.37,ice);
  }
  slab(-41.86,Y-2.66,42.1,Y-.27,4.76,13.26,slate);
  for(int i=0;i<61;i++){
   F u=-41.81f+1.37f*i;
   bar({u,Y-.32f,4.87},{u,Y+1.21f,4.87},.051,ivory);
   bar({u,Y-2.42f,4.87},{u+1.34f,Y-.39f,4.87},.084,cloud*.6);
  }
  for(F y:{Y-2.44f,Y-.24f,Y+1.21f})bar({-41.9f,y,4.94},{42.05f,y,4.94},.17f,y<Y-.5f?cable*1.32f:ivory*1.48f);
  for(int i=-8;i<=8;i++){
   F u=5.16*i;
   bar({u,Y,3.35},{u,Y+2.33f,3.35},.087f,cloud);
   dotlight({u,Y+2.37f,3.51},sun*1.66,1.67);
  }
  for(int k=0;k<10;k++){
   F u=fmodf(83.71f+k*9.41f+s.sec*(k%2?13.74f:-17.1f)+421,83.71f)-41.87f;
   slab(u,Y,u+2.47,Y+.88,2.11,2,slate);
   dotlight({u,Y+.59f,2.31},k%2?V{1.65,.12,.065}:ivory*1.63,1.56);
  }
  for(int k:{-1,1})for(int side:{0,1}){
    F e=side?.49f:1.f;
    for(int i=0;i<36;i++){
      F u=i/36.f,v=(i+1)/36.f;
      V a=rope(k,u,side),b=rope(k,v,side);
      bar(a,b,.177f,cable*(1.91f*e),5);
      if(i%2==0){
       bar(a,{a.x,Y+.14f,a.z},.064f,cable*(.87f*e));
       dotlight(a,cable*.95f,1.11f);
      }
      V m=shell(k,u,1,side),n=shell(k,v,1,side);
      V p=shell(k,u,0,side),q=shell(k,v,0,side);
      quad(m,n,q,p,w*(e*(.55f+.29f*sq(cosf(u*6.6)))));
      if(side==0){
       quad(m,n,shell(k,v,1,1),shell(k,u,1,1),V{.068,.147,.302});
       quad(p,q,shell(k,v,0,1),shell(k,u,0,1),V{.248,.44,.64});
       for(int h=1;h<6;h++)bar(mix(m,p,h/6.f)+V{0,0,.17},mix(n,q,h/6.f)+V{0,0,.17},.078f,cable*(.61f+h*.098f));
      }
      bar(m,n,.242f,cable*(1.83f*e));bar(p,q,.18f,ivory*(1.56f*e));
    }
  }
  slab(main-2.66,66.83,main+2.66,70.57,3.28,9.35,cloud);
  bar({main-2.72f,70.52,3.39},{main+2.72f,70.52,3.39},.36,ivory);dotlight({main,70.91,3.38},ivory*1.81,3.3);
  disk({main,45.5,2.46},3.26,ivory*1.27);
  cord(arc({main,45.5,2.63},3.38,0,360,48),.162,cable);
  dotlight({main,45.6,2.9},ivory,6.45f);
 }
 Line left;
 for(int i=20;i>=0;i--)left.push_back(rope(-1,i/20.f,0)+V{0,0,.45});
 left.push_back({main-3,Y+.61f,5.43});left.push_back({41.76,Y+.61f,5.43});
 left.push_back({41.76,Y-2.41f,5.43});left.push_back({-41.55,Y-2.41f,5.43});
 Line l,r;
 for(int i=0;i<25;i++)l.push_back(shell(1,i/24.f,0,0)+V{0,0,1});
 for(int i=24;i>=0;i--)l.push_back(shell(1,i/24.f,1,0)+V{0,0,1});
 for(int i=4;i<=20;i++)r.push_back(rope(1,i/20.f,0)+V{0,0,.46});
 r.push_back({34.97,Y+1.46f,5.48});r.push_back({18.8f,Y+1.46f,5.48});
 trace(0,left,.036,.047);trace(1,l,0,-.036);trace(2,r,.106,-.105);
}
// Haixinsha. Four mast pairs carry eight open, slatted light screens.
void Landmark::sails(){
 auto mastX=[](int i){return -27.38f+18.28f*i;};
 auto mastY=[](int i){return 58.95f+3.04f*cosf((i-1.52f)*1.31f);};
 auto screen=[&](int i,int sign,F u,F v){
   F lip=sign==-1?7.92f:6.87f;
   F X=mastX(i)+sign*(.61f+lip*u*(.987f-.12f*v)+.46f*sinf(pi*v)*u);
   F Y=9.4f+v*(mastY(i)-12.2f)-(v*14.24f+1.98f)*u-1.61f*u*(1-u);
   F Z=1.5f+2.38f*u+1.39f*sinf(v*pi)-.61f*i;
   return V{X,Y,Z};
 };
 if(on){
  seat(37.84,6.77,5.7,slate*1.57);
  F tt=s.sec;
  for(int i=0;i<4;i++){
   F p=mastX(i),h=mastY(i),z=1.5-.61*i;
   slab(p-1.5,5.9,p+1.5,10.45,z+1.1f,3.18,cloud*.55f);
   for(int k:{-1,1}){
    bar({p+k*.51f,6,z},{p+k*.26f,h,z},.183f,cloud,5);
    bar({p+k*.26f,h,z},{p,h+2.84f,z},.136f,ivory);
    bar({p+k*1.31f,7.11,z-6.9f},{p,h,z},.114,cloud*.66f);
    bar({p,h,z},screen(i,k,1,.93),.065,ivory);
    for(int j=0;j<36;j++){
     F v=j/36.f,u=(j+1)/36.f;
     for(int col=0;col<5;col++){
      F a=col*.2f,b=(col+1)*.2f;
      V m=screen(i,k,a,v),n=screen(i,k,b,v);
      F water=.5f+.5f*cosf(m.x*.205f+m.y*.13f-tt*1.7f);
      F horizon=19.64f+3.78f*sinf(.163f*m.x+tt*1.56f)+2.48f*cosf(.38f*m.x-tt*1.26f);
      F sunline=gauss(m.y,horizon,1.44f);
      F path=gauss(m.y,horizon+8+4.7f*water,3.56f);
      F sky=sm(.045f,.76f,v);
      V color=mix(V{.025,.383,.529},V{.024,.103,.331},sky)*(.59f+.44f*water+.28f*rnd(j+71,i));
      color+=V{.223,.65,.92}*path+ivory*(sunline*1.48f+.025f)+V{.45,.18,.198}*powf(v,4);
      quad(m,n,screen(i,k,b,u),screen(i,k,a,u),color);
     }
     bar(screen(i,k,0,v)+V{0,0,.076},screen(i,k,1,v)+V{0,0,.076},.103,slate*.7f);
     bar(screen(i,k,1,v),screen(i,k,1,u),.136,ice*1.27f);
    }
    for(int b:{0,1})bar(screen(i,k,0,b),screen(i,k,1,b),.188f,ivory*1.28f);
    dotlight(screen(i,k,1,1),sun*1.04f,2.34f);
   }
   needle(p,h+2.75,z,1.92);dotlight({p,h+4.46f,z},ice*1.62f,3.05);
  }
  for(int j=0;j<15;j++)dotlight({-35.f+j*5,6.78f,5.87f},ice,1.92f);
 }
 auto lam=[&](int a,int b,F bottom,F height){
    Line l;for(int i=a;i<=b;i++)for(int k:{-1,1})l.push_back(screen(i,k,1,height)+V{0,0,.61f});
    for(int i=b;i>=a;i--)for(int k:{1,-1})l.push_back(screen(i,k,1,bottom)+V{0,0,.61f});
    return l;
 };
 trace(0,lam(0,0,.735,1),0,.10);
 trace(1,lam(0,0,.39,.63),.052,.13);
 trace(2,lam(0,0,0,.295),.113,-.147);
 trace(3,{{-16,34.12,3.9},{-9.1,60.12,3.7},{-3,43.7,4.57},{9,60.11,3.4},{17.81,42.1,3.59},{27.28,55.61,3.6},{34.07,41.22,3.4},{32.88,33.18,3.2},{-4,33.18,4}},.013,.061);
 trace(4,lam(1,3,.0,.628),.061,-.055);
 trace(5,rect(1.8,23.25,29.76,30.45,4.12),.085,.047);
 trace(6,rect(1.8,10.8,29.76,19.8,4.12),.113,.046);
 trace(7,rect(11.13,24.21,15.86,28.9,4.29),.115,.031);
 trace(8,rect(11.13,12.19,15.86,17.54,4.29),.155,.018);
}
