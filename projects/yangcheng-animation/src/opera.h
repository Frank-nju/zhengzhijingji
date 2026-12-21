#pragma once
// A folded, triangulated shell for each of the opera house foyers.
void Landmark::opera(){
 auto tile=[&](V a,V b,V c,int kind,int seed){
   F side=max(len(a-b),max(len(b-c),len(c-a)));
   int k=clamp(int(side/3.38f),2,11);
   auto pt=[&](int i,int j){return a+(b-a)*(F(i)/k)+(c-a)*(F(j)/k);};
   V norm=unit(cross(b-a,c-a));F sn=fabsf(dot(norm,unit(V{-.34,.69,.89})));
   V rim=kind==1?V{.056,.13,.186}:V{.16,.234,.34};
   int index=0;
   auto cell=[&](V p,V q,V r){
     V m=(p+q+r)/3.f;
     F u=rnd(seed,++index),z=(.63f+.31f*u)*(.58f+.62f*sn);
     V base={.21,.298,.449};
     if(kind==2)base=V{.56,.633,.71};if(kind==3)base=V{.064,.113,.192};
     if(kind==1){
       F line=gauss(m.x+21.f*s.cam.az-.36f*m.y,-11,8)+gauss(m.x+14.f*s.cam.az-.21f*m.y,17,5.6f);
       base=V{.018,.103,.172}+V{.41,.73,.75}*(.295f*line+.32f*u);
       base+=V{1,.38,.041}*(.96f*sm(21,7,m.y)*(.55f+.41f*u));
     }
     tri(p,q,r,base*z);V w{0,0,.05f};
     F thick=kind==1?.104f:.036f;
     for(auto m:{make_pair(p,q),make_pair(p,r),make_pair(q,r)})bar(m.first+w,m.second+w,thick,rim*.63f,3);
   };
   for(int i=0;i<k;i++)for(int j=0;j<k-i;j++){
     cell(pt(i,j),pt(i+1,j),pt(i,j+1));if(j+i+1<k)cell(pt(i+1,j),pt(i+1,j+1),pt(i,j+1));
   }
   V d{0,0,.15f};bar(a+d,b+d,.1,cloud*.69f);bar(b+d,c+d,.104,cloud*.52f);bar(c+d,a+d,.087,cloud*.42f);
 };
 // The three planes facing the river also carry the three rising strokes.
 V a{-39,16,-1},b{-32,34,-7},c{-10.2,43,-8},d{6.4,36,-6},e{10.5,18,-1.2},f{3.6,7,1.2},g{-34.32,7,1.75};
 V u{-32,25,3.7},v{-18,32,5.2},w{1.74,23.48,4.02},h{-5.95,12.1,5.14},j{-28.63,11,5.5};
 V l{7.44,17,3},m{14.2,29,-1},p{28.3,35,-3.1},q{37.63,26.06,-2.4},k{38.05,11,1.62},y{29.1,6,3.5},z{10.5,6,4.1};
 V i{15.5,19,6.1},o{31.7,24.91,4.85},r{33.29,13.18,5.71};
 if(on){
  seat(38.5,5.87,6.7,V{.17,.23,.29});
  for(int st=0;st<5;st++)slab(-28+st*.65,5.72+.28*st,1-st*.65,6.03+.28*st,6.77-st*.78,7,V{.26,.27,.31});
  int count=5;auto fac=[&](V a,V b,V c,int id){tile(a,b,c,id,++count);};
  auto rear=[&](Line t,V peak){
   for(int n=0;n<t.size();n++){
    V x=t[n],y=t[(n+1)%t.size()],X=mix(peak,x,.91f)-V{0,0,13},Y=mix(peak,y,.91f)-V{0,0,13};
    fac(x,y,Y,3);fac(x,X,Y,0);tri(peak-V{0,0,12},X,Y,deep);
   }
  };
  rear({a,b,c,d,e,f,g},{-12,23,0});rear({l,m,p,q,k,y,z},{21,21,-1});
  fac(a,b,u,0);fac(b,c,v,2);fac(b,v,u,0);fac(c,d,v,0);fac(d,v,w,2);fac(w,d,e,0);
  fac(w,e,h,1);fac(h,e,f,0);fac(h,f,g,3);fac(h,g,j,1);fac(g,j,a,2);fac(a,j,u,0);
  fac(u,v,j,1);fac(v,h,j,1);fac(v,w,h,1);
  fac(l,m,i,3);fac(m,p,i,2);fac(p,q,o,0);fac(p,o,i,1);fac(o,q,k,2);fac(o,k,r,0);fac(r,k,y,0);
  fac(r,y,z,1);fac(r,z,i,1);fac(i,o,r,1);fac(i,l,z,2);
  for(auto path:vector<Line>{{a,b,c,d,e},{u,v,w},{j,h,e},{l,m,p,q},{i,o,q},{z,r,k}}){
   for(auto &P:path)P.z+=.22f;
   cord(path,.123f,V{.68,1.064,1.34});
  }
  for(int t=-34;t<34;t+=2){
   pane(t,5.86,t+1.61,7.06,3.05,ivory*.17f,ivory*.7f);if(t%6==0)dotlight({F(t),6.39,5.96},sun*.76,2.46);
  }
 }
 V D{0,0,.49};auto patch=[&](Line t){for(auto&P:t)P+=D;return t;};
 trace(0,patch({u,b,c,d,w,v}),0,.07);
 trace(1,patch({b,c,v}),.037,.039);trace(2,patch({v,d,w}),.054,-.072);
 trace(3,patch({u,v,w,mix(w,h,.28f),mix(u,j,.26f)}),.029,.071);
 trace(4,patch({mix(u,j,.26f),mix(w,h,.28f),h,f,g,j}),.057,-.071);
 trace(5,patch({mix(u,j,.49f),mix(w,h,.52f),h,j}),.1,.04);
 trace(6,patch({a,j,g}),.115,.13);trace(7,patch({h,e,f}),.123,-.09);
 trace(8,patch({m,p,o,i}),.012,-.052);trace(9,patch({i,o,k,r}),.067,.044);
 trace(10,patch({z,i,r,y}),.127,-.06);
}
// A rounded dark diagrid to the west. The eastern tower has vertical
// terracotta fins, inset terraces and alternating crown heights.
void Landmark::towers(){
 const F X=-15.07f,cap=75.8f;F east=13.21f;
 auto west=[&](F a,F u,F add=0){
  F r=9.22f+1.03f*sinf(pi*u)-1.46f*u*u+add;
  return V{X+r*sinf(a),3+u*(cap-3),-5.2f+r*.98f*cosf(a)};
 };
 if(on){
  seat(29,6.63,6.22,slate);
  int gl=s.skin(1,.83f*light,.78,-.079f*(x+X)+2.37f*s.cam.az,1184);
  for(int j=0;j<32;j++){
   F a=ta*j/32,b=ta*(j+1)/32;
   for(int i=0;i<14;i++){
    F u=i/14.f,v=(i+1)/14.f;
    s.glass(west(a,u)+dx,west(b,u)+dx,west(b,v)+dx,west(a,v)+dx,gl);
    bar(west(a,u,.047),west(a,v,.047),.055,V{.08,.29,.47});
   }
   tri({X,cap,-5.2f},west(a,1),west(b,1),V{.19,.39,.57});
   for(F u:{.28f,.55f,.78f,.932f,.958f,.987f,1.f})bar(west(a,u,.16),west(b,u,.16),u>.957?.195f:.115f,u>.931?V{.23,1.32,1.92}:V{.098,.49,.79});
  }
  for(int j=0;j<6;j++)for(int dir:{-1,1}){
    F base=ta*j/6;
    for(int i=0;i<48;i++){
      F u=i/48.f,v=(i+1)/48.f;
      bar(west(base+dir*u*5.84,u,.16f),west(base+dir*v*5.84,v,.16f),.158f,V{.22,.741,1.07}*(.79f+.25f*cosf(u*5)));
    }
  }
  dotlight(west(0,1,.26),cool*1.7,3.1);
  auto shaft=[&](F l,F r,F y,F h,F z,int id){
   V a{l,y,z},b{r,y,z},c{r,h,z},d{l,h,z},D{0,0,-13};
   int gl=s.skin(.948f,light,1,-.079f*(x+east)+s.cam.az*2.87f+.32f,126+id);
   s.glass(a+dx,b+dx,c+dx,d+dx,gl);s.glass(a+dx,d+dx,d+D+dx,a+D+dx,gl,1);s.glass(b+dx,c+dx,c+D+dx,b+D+dx,gl,1);
   quad(c,d,d+D,c+D,cloud*.4f);
   for(F X=l+.15;X<r;X+=.84)bar({X,y,z+.095f},{X,h,z+.095f},.0777f,ivory*(.37+.19*rnd(round(X*4),id)));
   for(int ix:{0,1}){
     F X=ix?r:l;bar({X,y,z+.17f},{X,h,z+.17f},.152,ivory*1.24);
     for(F Z=z-1.15f;Z>z-12;Z-=1.34f)bar({X,y,Z},{X,h,Z},.064f,cloud*.46);
   }
   for(int k=0;k<3;k++)bar({l,h-.42f*k,z+.1f},{r,h-.42f*k,z+.1f},.11,(k==0?ivory:cloud)*1.33);
   for(F b=y+2;b<h-1.8;b+=1.27)bar({l,b,z+.09f},{r,b,z+.09f},.044f,slate*.61);
  };
  shaft(1.16,25.67,5.3,30.13,4.54,2);
  shaft(2.49,24.12,30.13,55.26,3.6,3);
  shaft(4.14,23.38,55.26,71.21,2.96,5);
  shaft(4.14,21.35,71.21,84.26,2.4,7);
  shaft(4.14,13.09,84.26,90.42,2.4,8);
  for(int j=0;j<4;j++){
   F X=1.24f+j*.56f;
   bar({X+3.18f,6,4.87f},{X+3.18f,90.51,2.93},.13,ivory*.88);
  }
  dotlight({4.14,90.56,2.51},sun*1.15,3.69);dotlight({21.36,84.32,2.87},ivory,2.31);
  for(F p:{-28.4f,-3.f,26.83f}){
   F h=p<0?12.3:16.8;
   slab(p-1.8,4,p+1.87,h,4.84,7,slate);
   for(int j=7;j<h;j++)pane(p-1.6,j,p+1.7,j+.42,4.91,warm*.27f,cool*.45f);
  }
 }
 Line A,B;
 auto make=[&](Line&l,F a,F b){
  for(int i=0;i<=9;i++)l.push_back(west(mix(-1.48f,1.48f,i/9.f),b,.46));
  for(int i=0;i<=9;i++)l.push_back(west(mix(1.48f,-1.48f,i/9.f),a,.46));
 };
 make(A,.78f,1);make(B,.061f,.78f);
 trace(0,A,0,-.046);trace(1,B,.073,.028);
 trace(2,{{1.16,6,5},{1.16,30.13,5},{2.49,55.26,4.15},{4.14,55.26,3.9},{4.14,90.42,2.85},{13.09,90.42,2.85},{13.09,84.26,2.85},{21.35,84.26,2.85},{23.38,71.21,3.49},{24.12,55.26,4.01},{25.67,30.13,5},{25.67,6.2,5}},.03,.071);
}
