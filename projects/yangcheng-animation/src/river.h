#pragma once
#include "base.h"
void Stage::distant(){
 group("07 • River district");
 F fade=.26f+.74f*appear;
 box({-790,-2,-255},{790,.23f,-32},V{.012,.03,.066}*fade);
 // Several layers of low quays blend into the distant blocks.
 for(int j=-86;j<=86;j++){
   F x=j*7.32f+1.5f*rnd(j);
   if(!visible(x,146))continue;
   F h=1.8f+rnd(j,137)*5.77f;
   F dep=-41.f-7*rnd(j,911),w=2.71f+1.18f*rnd(j,331);
   V c=V{.009,.023,.042}*(.8f+.58f*rnd(j,1112))*fade;
   box({x-w,0,dep-7},{x+w,h,dep},c);
   for(int k=0;k<6;k++){
    V p={x+.21f*w*(k-3),.56f+.42f*h,dep+.03f},u={.29,0,0},v={0,.34f,0};
    if(rnd(j,k+731)>.37f)quad(p,p+u,p+u+v,p+v,mix(gold,ice,rnd(j,k+556))*fade*.315f);
   }
 }
 for(int k=0;k<3;k++){
  F z=-146+k*45,scale=k==0?1: .7;
  for(int j=-60;j<=60;j++){
   int id=1000+500*k+j;F x=j*12.75f+4*rnd(id);
   if(!exporting&&abs(x-cam.target.x-z*cam.view.x)>.75*cam.sw+105)continue;
   F h=6+(12+15*sq(rnd(id,13)))*rnd(id,701)*scale;
   if(k==0&&rnd(id,241)>.86)h+=12;
   F d=z-12*rnd(id,602),w=4.75+3.26*rnd(id,7);
   V c=mix(V{.052,.101,.16},V{.011,.033,.065},k*.5f)*(.83f+.21f*rnd(id,15))*fade;
   box({x-w,0,d-11},{x+w,h,d},c);
   if(rnd(id,50)<.54)box({x-w*.66f,h,d-8},{x+w*.66f,h+1.9f,d-1.1f},c);
   int N=h/2.24;
   for(int r=0;r<N;r++)for(int p=0;p<4;p++){
     F a=rnd(9*r+p,id);
     if(a<.62f)continue;
     V o={x-w*.87f+w*p*.462f,1.2f+r*2.19f,d+.011f},l={w*.30f,0,0},t={0,.58f,0};
     quad(o,o+l,o+l+t,o+t,c+mix(ice,gold,rnd(p+34*r,id))*(.148f*fade*(a-.31f)));
   }
  }
 }
 // Parallel quay on the far bank, interrupted warm lamps.
 box({-785,0,-75},{785,2,-54},V{.012,.031,.049}*fade);
 for(int i=-110;i<111;i++){
   F x=i*6.8f;
   if(!exporting&&abs(cam.target.x-x)>cam.sw*.77+73)continue;
   V o={x,.81,-53.89f},l={.82,0,0},v={0,.33,0};
   quad(o,o+l,o+l+v,o+v,ivory*(fade*(.21f+1.05f*rnd(i,311))));
 }
}
void Stage::waterfront(){
 group("01 • Promenade");
 const V edge={.023,.058,.10};
 box({-330,-.08f,-38},{330,2,11.8f},edge*(.45f+.55f*appear));
 box({-330,.58f,11.82f},{330,1.01f,11.98f},night*.68f);
 box({-330,1.79f,11.82f},{330,2.f,12.1f},brass*.84f);
 box({-330,2.01f,-26},{330,2.62f,3.9f},V{.004,.014,.026});
 for(int i=-55;i<55;i++){
   F x=i*6.f;if(!visible(x,71))continue;
   for(int j=0;j<5;j++){
    F z=3.89f-6*j;
    V a={x,2.645f,z},u={5.937f,0,0},v={0,0,-5.923f};
    F m=.93f+.19f*rnd(i,j+122);
    V stone=V{.011,.034,.055}*m;
    grad(a,a+u,a+u+v,a+v,stone*(j?.72f:.64f),stone*(j?.837f:.417f));
   }
   // The rear parapet has short glass and brass rail panels.
   V p={x,2.66f,-25.24f},v={0,1.75f,0},u={5.93f,0,0};
   grad(p,p+u,p+u+v,p+v,deep*.7f,slate*.61f);
   rod(p+v,p+v+u,.062f,ivory*(.44f*appear));
   rod(p,p+v,.066f,slate*.84f);
   F l=1.63f+rnd(i,55)*3.95f;
   V b={x+2.64f,2.68f,3.07f},width={l,0,0},dd={0,0,-.139f};
   quad(b,b+width,b+width+dd,b+dd,gold*(.38f*appear));
 }
 for(int i=0;i<8;i++){
  F m=Q.x[i],level=sm(.665f,.966f,(*g)[i].t)*(.24f+.71f*gauss(m,cam.track,49));
  if(level<.004)continue;
  for(int j=0;j<16;j++){
    F x=m-30+j*3.72f,dd=level*(.243f+.716f*rnd(j,i+175));
    V a={x,2.704f,3.f},u={3.66f,0,0},v={0,0,-11};
    grad(a,a+u,a+u+v,a+v,ivory*(.126f*dd)+deep,deep*.85f);
  }
 }
 box({-330,2.015f,5.18f},{330,2.034f,10.91f},V{.011,.023,.043});
 for(int k=-55;k<55;k++){
   F x=k*6.f;
   if(!visible(x,52))continue;
   V o={x,.57,12.04},l={5.86,0,0},d={0,.22,0};
   quad(o,o+l,o+l+d,o+d,ivory*(.144f+.75f*appear*(.37f+.63f*rnd(k,877))));
   box({x,2.03f,7.9f},{x+2.8f,2.049f,8.01f},V{.21,.20,.164}*appear);
   box({x,.14f,12.05f},{x+.167f,1.98f,12.17f},V{.062,.053,.043});
   if(k%2==0){
     rod({x,2,10.96f},{x,3.48f,10.96f},.093f,brass);
     box({x-.122f,3.2f,10.84f},{x+.122f,3.65f,11.075f},ivory*(1.05f*appear+.14f));
     if(appear>.15f)spark({x,3.5,11.1},ivory*(.30f*appear),.67f);
   }
 }
 for(int k=0;k<21;k++){
   F x=fmodf(k*36.21f+sec*(k%2?12.1f:-10.6f)+1110,654)-327;
   if(!visible(x,15)||appear<.1f)continue;
   F z=k%2?7.23f:9.12f;
   box({x-1.18f,2.05f,z-.45f},{x+1.18f,2.53f,z+.45f},slate*.343f);
   box({x-.69f,2.53f,z-.36f},{x+.5f,2.76f,z+.34f},slate*.79f);
   V v={x+(k%2?1.15f:-1.15f),2.36f,z+.48f};
   spark(v,ivory*(.95f*appear),1.38f);
   spark({2*x-v.x,v.y,v.z},V{.78,.066,.022}*appear,.94f);
 }
}
void Stage::canton(){
 if(!visible(0,39))return; F a=1.f; int begin=tris.size();
 group("08 • Canton lattice");
 F h=124.2f*a;V c={.45f,2.7f,-10};
 auto pt=[&](F u,F k){
  F r=11.5f*sqrtf(sq(1-u*1.87f)+.222f);F angle=k+1.93f*u;
  return c+V{r*cosf(angle),u*h*.846f,r*sinf(angle)};
 };
 for(int i=0;i<26;i++){
   F k=ta*i/26;Line l;
   for(int j=0;j<=52;j++){
     F u=F(j)/52;l.push_back(pt(u,k));
     if(j%2==0)rod(pt(u,k),pt(u,k+ta/26),.087f,ice*(.66f+.23f*u),4);
     if(j%4==0&&j<52)rod(pt(u,k),pt(u+4.f/52,k-ta/26),.105f,ice*.91f,4);
   }
   tubes(l,.182f,(i%4==0?ivory:ice)*1.3f,4);
 }
 for(F e:{.079f,.68f,.897f,.981f,1.f})for(int i=0;i<48;i++)rod(pt(e,ta*i/48),pt(e,ta*(i+1)/48),e>.95f?.45f:.185f,ivory*1.49f);
 rod(c+V{0,h*.846f,0},c+V{0,h,0},.62f,ice*1.34f);
 V tip=c+V{0,h,0};spark(tip,ivory*(2+2*gauss(f,1220,17)),5.11f);
 F dim=.54f+.39f*sm(1125,1220,f)-.42f*cam.zoom;
 for(int i=begin;i<(int)tris.size();i++){
  auto &m=tris[i];m.a.c*=dim;m.b.c*=dim;m.c.c*=dim;
 }
}
