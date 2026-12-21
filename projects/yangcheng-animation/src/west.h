#pragma once
// Guangzhou Circle. A deep open bore and two gilded faces around the office floors.
void Landmark::coin(){
 const F R=33.25f,r=11.93f;V o{0,35.84,3.62};V A{.82,.361,.069},B{.173,.080,.026},silk{1.22,.755,.211};
 if(on){
  seat(27.83,5.81,3.89,brass);
  const int N=128;
  auto p=[&](F rr,F a,F dz=0.f){return o+V{rr*cosf(a),rr*sinf(a),dz};};
  for(int i=0;i<N;i++){
   F a=ta*i/N,b=ta*(i+1)/N,ca=cosf(a);
   F f=.34f+.31f*abs(ca)+.37f*sq(cosf(2.07f*a+s.cam.az*2.57f));
   quad(p(R,a),p(R,b),p(R,b,-12.5),p(R,a,-12.5),B*(.59f+.61f*sinf(a)));
   quad(p(r,a),p(r,b),p(r,b,-12.5),p(r,a,-12.5),V{.155,.066,.023}*(.69f-.5f*sinf(a)));
   quad(p(R,a,-12.5),p(R,b,-12.5),p(r,b,-12.5),p(r,a,-12.5),B*.39f);
   for(F u:{R-.38f,R-1.31f,r+.6f,r+1.29f}){
    quad(p(u-.23,a),p(u-.23,b),p(u+.23,b),p(u+.23,a),A*f);
    bar(p(u,a,.16),p(u,b,.16),.119f,silk*f);
   }
   if(i%2==0)bar(p(r,a),p(r,a,-12.5),.102,silk*.45);
   for(int j=0;j<10;j++){
    F s0=mix(r,R,j*.1f),s1=mix(r,R,(j+1)*.1f);
    F g=.115f+.27f*sq(cosf(a*2-.6f))+.121f*rnd(i,71*j)+.62f*sq(cosf(3.5f*a+s.cam.az*4))*sq(sinf(a*1.5f+.34f));
    V col=mix(B,A,g);col+=cloud*(.027f+.092f*ca*ca*sq(sinf(a*3)));
    quad(p(s0,a,-.23),p(s0,b,-.23),p(s1,b,-.23),p(s1,a,-.23),col);
   }
   if(i%2==0)bar(p(r+1.4f,a,.014f),p(R-1.27f,a,.014f),.057f,A*(.8f+.42f*f));
   if(i%8==0)dotlight(p(R-.42f,a,.21f),sun*.6f,1.7);
  }
  for(int j=-16;j<=16;j++){
    F v=j*1.951f,y=v+o.y;
    F xr=sqrtf(max(.0f,sq(R-1.42f)-v*v)),xl=sqrtf(max(.0f,sq(r+1.66f)-v*v));
    if(xr<xl)continue;
    for(int k:{-1,1}){
     V col=V{.071,.044,.037}*(.67f+.47f*rnd(k,j));
     F u=k*xl,w=k*xr;
     pane(u,y-.42,w,y+.24,3.66,col*.5f,col);pane(u,y+.24,w,y+.44,3.69,A*.86f,silk*.99f);
     int bays=int((xr-xl)/1.5f);
     for(int h=0;h<bays;h++){
       F q=mix(u,w,(h+.08f)/bays),q2=mix(u,w,(h+.89f)/bays);
       V cc=rnd(h+102*k,j)>.66f?sun*(.24f+.57f*rnd(j+82,h)):V{.034,.051,.069};
       pane(q,y-.26,q2,y+.15,3.71,cc*.33f,cc);
     }
    }
  }
  for(int z=0;z<5;z++){auto ring=arc(o+V{0,0,-.49f-2.8f*z},r-.07f,0,360,72);cord(ring,.126f,ivory*(.55f-.083f*z));}
  for(int k=0;k<7;k++){
    F y=10+k*7.78f,w=sqrtf(R*R-sq(y-o.y));
    for(int p:{-1,1})slab(p*(w-2.82f),y-2.5f,p*(w+.16f),y+2.45f,-.41f,6.3f,brass*.45f);
  }
 }
 o.z=4.31f;
 trace(0,slice(o,64,118,R-.4f,r+4.f),.0f,.127f);
 trace(1,slice(o,129,216,R-.4f,r+5.55f),.052f,.055f);
 trace(2,slice(o,221,325,R-.4f,r+1.2f),.072f,.042f);
 trace(3,slice(o,-29,52,R-.4f,r+3.7f),.127f,-.132f);
}
// Recessed lit arch, voussoirs and a stone sill.
void Landmark::archWindow(F C,F y,F w,F h,F z,V trim,int id){
 F r=w/2,top=y+h-r;
 V glow=mix(V{.98,.51,.154},V{.25,.485,.51},rnd(id,938)>.82f?.83f:.04f)*(.42f+.54f*rnd(id,30));
 pane(C-r,y,C+r,top,z,glow*.31f,glow);
 for(int i=0;i<14;i++){
  F a=i*pi/14,b=(i+1)*pi/14;V o{C,top,z},l{cosf(a),sinf(a)},u{cosf(b),sinf(b)};
  tri(o,o+l*r,o+u*r,glow);
  V add{0,0,.12f};
  quad(o+l*r+add,o+u*r+add,o+u*(r+.32)+add,o+l*(r+.32)+add,trim*(.583f+.38f*rnd(i,id)));
  if(i%3==1)bar(o+add,o+l*r+add,.062f,night);
 }
 for(int i:{-1,1})slab(C+i*r-.12,y,C+i*r+.12,top,z+.25,.38,trim*.63f);
 bar({C,y,z+.12f},{C,top,z+.12f},.093f,night);
 bar({C-r,top,z+.12f},{C+r,top,z+.12f},.105f,night);
 bar({C-r,y+h*.33f,z+.12f},{C+r,y+h*.33f,z+.12f},.056f,night);
 slab(C-r-.35,y-.31,C+r+.35,y,z+.38,.46,trim);
}
void Landmark::customs(){
 const V stone{.64,.46,.311},sand{.343,.243,.164},jade{.041,.133,.131};
 F cz=5.61f;V face{0,46.06,cz};
 if(on){
  seat(37.25,4.59,5.91,sand);
  slab(-36,4,36,26.99,1.22,17.5,sand*.53f);
  for(F y:{4.29f,10.44f,18.78f,26.47f,27.13f,28.02f}){
   slab(-36.43,y-1,36.43,y-.21,3.54,18,stone*.69f);
   slab(-36.9,y-.21,36.9,y+.11,3.84,18,stone);
   bar({-36.9f,y,3.94f},{36.9f,y,3.94f},.097,ivory*1.46f);
  }
  for(int i=-6;i<=6;i++){
   F u=i*5.412f;
   archWindow(u,4.38,3.61,5.35,1.45,stone,i+8);
   archWindow(u,11.14,2.77,6.61,1.49,stone,i+28);
   archWindow(u,19.28,2.91,6.11,1.48,stone,i+65);
   for(int k=-2;k<=2;k++){
     F q=u+k*.95f;
     bar({q,11,3.39},{q,12.15,3.39},.092f,stone);
     bar({q,19,3.39},{q,20.16,3.39},.094f,stone);
   }
  }
  for(F y:{12.2f,20.18f})bar({-36,y,3.4f},{36,y,3.4f},.128f,stone);
  for(int k=-7;k<=7;k++){
   F u=(k+.5f)*5.41f;if(abs(u)>36)continue;
   slab(u-.71f,4.23,u+.71f,10.43,3.33,2.2,stone*.77f);
   for(int j=0;j<7;j++)bar({u-.71f,4.8f+j*.77f,3.37},{u+.71f,4.8f+j*.77f,3.37},.057,sand);
   bar({u,10.6,3.42},{u,25.72,3.42},.51,stone*1.28f,10);
   for(int j=0;j<3;j++){
     F b=.61f+j*.121f;slab(u-b,25.48f+j*.27f,u+b,25.75f+j*.27f,4.15,1.46,stone);
   }
   slab(u-.78,10.46,u+.78,11.45,4.08,1.77,stone);
  }
  for(int k:{-1,1}){
   F p=k*32.24f;
   slab(p-3.64,28,p+3.64,30.5,3.06,11,stone*.7f);
   for(int j=0;j<4;j++)slab(p-3.51+.44*j,30.4+j*.62,p+3.51-.44*j,31.02+j*.62,3.21f-.4f*j,10,j==3?stone:jade);
   bar({p-3.66f,29.72,3.15f},{p+3.66f,29.72,3.15f},.15,sun);
  }
  slab(-7.72,27.9,7.72,31.44,4.47,16,stone);
  for(int j=-1;j<=1;j++)archWindow(j*4.63,28.56,3.26,2.36,4.56,sand,4+j);
  for(int i=0;i<3;i++){
   F w=6.58-.8*i,y=31+i*4.42f;
   slab(-w,y,w,y+4.5f,4.44,12,stone*.83f);
   for(int j=-1;j<=1;j++)archWindow(j*(w*.57f),y+.25,2.26,3.74,4.51,sand,j+i*3);
   slab(-w-.55f,y+3.88,w+.55f,y+4.48,4.98,13,stone);
   bar({-w-.49f,y+4.18f,5.03},{w+.49f,y+4.18f,5.03},.134,ivory);
  }
  slab(-5.3,41.1,5.3,51.12,4.8,11.4,stone*.77f);
  slab(-5.89,50.1,5.89,51.1,5.27,12,stone);
  for(int i:{-1,1})bar({i*4.95f,41.56,5.07},{i*4.95f,50.12,5.07},.35,ivory,7);
  // Copper cupola and raised seams
  auto dome=[](F a,F v){F w=5.03f*cosf(v*pi*.5f)+.55f;return V{w*cosf(a),51.2f+6.1f*sinf(v*pi*.5f),w*sinf(a)-.38f};};
  for(int j=0;j<24;j++){
   F a=j*ta/24,b=(j+1)*ta/24;
   for(int i=0;i<7;i++){
    F v=i/7.f,u=(i+1)/7.f;
    quad(dome(a,v),dome(b,v),dome(b,u),dome(a,u),jade*(1.22f+.6f*sinf(a*2)+v*.38f));
    if(j%2==0)bar(dome(a,v),dome(a,u),.105,brass*1.7f);
   }
  }
  disk(face-V{0,0,.25},4.24,night,48);disk(face,3.59,ivory*1.45,48);
  cord(arc(face,3.8,0,360,48),.18,brass);
  for(int i=0;i<12;i++){F a=ta*i/12;V T{cosf(a),sinf(a)},Z{0,0,.08f};bar(face+T*2.64f+Z,face+T*3.28f+Z,.128,night);}
  bar(face+V{0,0,.14f},face+V{-1.91,1.29,.14},.19,night);bar(face+V{0,0,.15},face+V{2.29,1.55,.15},.146,night);
  disk(face+V{0,0,.18},.38f,deep);needle(0,57.25,0,6.34);
  for(int j=-6;j<=6;j++)dotlight({5.45f*j,10.45,4.04},sun*.85f,1.83);
 }
 trace(0,{{-35.1,4.25,4.3},{-35.1,27.8,4.3},{-8.12,27.8,4.3},{-8.12,18.7,4.3},{-19,18.7,4.3},{-19,10.5,4.3},{-29.36,10.5,4.3},{-29.36,4.25,4.3}},0,-.057);
 trace(1,arc(face+V{0,0,.23},3.6,0,360,30),.02,.108);
 trace(2,{{-8.09,27.94,4.5},{-2.66,27.94,4.5},{-2.66,10.46,4.5},{36.72,10.46,4.5},{36.72,4.35,4.5},{-8.09,4.35,4.5}},.125,-.054);
 trace(3,{{-6.11,32,5.1},{-5,50.11,5.1},{0,57.28,5.1},{5.57,50.1,5.1},{6.11,32,5.1},{8.13,28,4.6},{35.62,28,4.6},{35.62,10.66,4.6},{3.05,10.66,4.6},{3.05,27.97,4.6},{-6.1,27.97,4.6}},.043,.02);
 trace(4,rect(9.07,20.1,23.88,25.68,4.11),.135,.025);
 trace(5,rect(9.07,12.1,23.88,17.63,4.11),.151,.025);
}
