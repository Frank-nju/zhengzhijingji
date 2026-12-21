#pragma once
// A swept hip roof. Form the slopes in 3D and put individual round tiles,
// a fascia, brackets and ridge ornaments along the actual edge.
void Landmark::tileRoof(F y,F w,F z,F ht,F top,F back,V tile,F sweep,int count){
 auto surf=[&](F U,F T){
   F q=fabsf(U),a=sq(q);
   F h=y+sweep*(.2f*a+.8f*a*a*a)*(1-.86f*T)+ht*(.28f*T+.72f*sq(T));
   return V{U*mix(w,top,T),h,z-back*T-1.02f*sq(q)};
 };
 auto tint=[&](F u,F t){return tile*(.82f+.55f*t+.26f*cosf(u*4)+.16f*cosf(3*u+2*s.cam.az));};
 for(int k=0;k<count;k++){
   F u=2.f*k/count-1,v=2.f*(k+1)/count-1;
   F g=.87f+.215f*rnd(int(w*7),k);
   for(int j=0;j<6;j++){
    F a=j/6.f,b=(j+1)/6.f;
    V p=surf(u,a),q=surf(v,a),r=surf(v,b),s1=surf(u,b);
    quad(p,q,r,s1,tint(u,a)*g);
    V d{0,.077f,.053f};
    bar(p+d,s1+d,.077f,tint(u,a)*1.83f,3);
    if(k==0||k==count-1){
     V m=k==0?p:q,n=k==0?s1:r;
     auto side=[](V p){p.z=-24.f-p.z*.2f;return p;};
     quad(m,side(m),side(n),n,tint(u,a)*.65f);
     bar(m,n,.284f,tile*1.44f);
     bar(m+d*4,n+d*4,.104f,ivory);
    }
   }
   V p=surf(u,0),q=surf(v,0),d{0,-.71f,-.07f};
   quad(p,q,q+d,p+d,tile*.76f);bar(p,q,.153f,tile*1.6f);
   bar(p+d,q+d,.151f,ivory*.95f);
   V t=surf(u,1),r=surf(v,1);
   bar(t,r,.268f,tile*1.26f);
   if(k%2==0){
     V O=p+d;
     bar(O,O+V{0,-.73,-1.22},.18,warm*.77f);
     bar(O+V{0,-.73,-1.22},O+V{0,-.73,-2.81},.147,sun*.42f);
   }
 }
 for(int j:{-1,1}){
    V e=surf(j,0),p=surf(j*.68f,.67f);
    bar(e,e+V{j*.29f,.79,-.13},.185,brass*2);
    dotlight(e,sun*.68,1.87);
 }
}
void Landmark::hall(){
 const V tile{.034,.181,.388},cyan{.026,.239,.274},red{.63,.083,.028};
 if(on){
  seat(38.4,4.34,5.36,slate);
  slab(-35.45,4.24,35.45,21.27,-1.12,18,brick*.42f);
  slab(-26.08,18,26.08,28.62,-1.17,19,slate);
  for(int k=0;k<14;k++){
   F p=-32.64+5.035*k;
   archWindow(p,5.13,3.82,12,-.926,{.72,.45,.25},k);
   if(k<13)bar({p+2.51f,4.42,-.17f},{p+2.51f,20,-.17f},.49f,red*1.15f,7);
  }
  // The outer side roofs and the raised colonnade.
  tileRoof(19.91,39.7,2.01,7.57,26.17,6.49,tile,2.96,86);
  slab(-22,4.42,22,23.2,1.43,11,brick*.37f);
  for(int j=0;j<7;j++){
    F p=(j-3)*5.71;
    pane(p-2.23f,6.7,p+2.23f,17.27,1.68,V{.43,.074,.02},warm*.47f);
    for(int i=0;i<5;i++)pane(p-2.14+.88*i,11,p-1.45+.88*i,16.9,1.79,ivory*.28,ivory*.74f);
    for(int k=0;k<6;k++)bar({p-2.13f,11.33f+.98f*k,1.84},{p+2.13f,11.33f+.98f*k,1.84},.053f,brick*.58f);
    pane(p-2.36,17.81,p+2.36,19.58,1.66,cyan,cyan*.75f);
  }
  for(int j=0;j<8;j++){
   F p=(j-3.5f)*5.71f;
   bar({p,6.12,5.32},{p,20.73,5.32},.836f,red*1.38f,12);
   for(float y:{6.15f,6.82f,19.42f,20.17f,20.84f})bar({p,y-.31f,5.32},{p,y+.26f,5.32},1.035f,(y<10?cloud:brass)*1.18f,9);
   dotlight({p,7.12,6.25},sun*.66f,2.08);
  }
  for(int j=0;j<8;j++){
   F w=23-j*.31f;
   slab(-w,3+j*.41,w,3.41+j*.41,10.31f-j*.49,10,V{.34,.292,.219});
  }
  slab(-22.8,20.24,22.8,23.45,5.74,12,cyan*.73f);
  for(int j=-12;j<=12;j++){
   F p=j*1.76f;disk({p,21.68,5.86f},.525f,ivory*.71,6);
   slab(p-.4,22.56,p+.4,23.36,6.42,2.5,red);
  }
  tileRoof(24.25,25.61,7.43,7.64,15.46,8.28,tile,3.38,56);
  // The deep blue name panel remains plain during the clean open.
  slab(-6.8,19.48,6.8,23.68,6.69,.63,deep);
  boxLine(-6.67,19.62,6.67,23.55,6.78,.131,sun*.98f);
  boxLine(-6.31,19.99,6.31,23.24,6.8,.0525,brass);
  // Raised octagonal drum.
  auto oct=[](F u,int k,F r,F h){F a=(k-.5f)*ta/8,b=a+ta/8;return V{r*mix(sinf(a),sinf(b),u),h,r*mix(cosf(a),cosf(b),u)*.54f-8.7f};};
  for(int k=0;k<8;k++){
   quad(oct(0,k,22.93,23.9),oct(1,k,22.93,23.9),oct(1,k,22.93,35.43),oct(0,k,22.93,35.43),brick*.69);
   for(int i=0;i<8;i++){
    F u=(i+.08f)/8,v=(i+.89f)/8;
    quad(oct(u,k,23.13,29.1),oct(v,k,23.13,29.1),oct(v,k,23.13,33.93),oct(u,k,23.13,33.93),ivory*(.38f+.375f*rnd(i,k)));
    bar(oct(u,k,23.2,31.4),oct(v,k,23.2,31.4),.094,brick);
   }
   for(int l=0;l<2;l++){
    F h=l?37.1f:33.97f,top=l?.91f:22.5f,bh=l?51.84f:36.88f;
    auto roof=[&](F u,F t){F r=mix(l?25.54f:27.61f,top,t);return oct(u,k,r,mix(h,bh,t*(.48f+.52f*t))+sq(2*u-1)*(1-t)*1.68f);};
    for(int i=0;i<20;i++){
     F u=i/20.f,v=(i+1)/20.f;
     for(int j=0;j<6;j++){
      F a=j/6.f,b=(j+1)/6.f;
      V P=roof(u,a),T=roof(u,b),c=tile*(.93f+.11f*j+.267f*cosf(k*1.59f)+.083f*rnd(i,j));
      quad(P,roof(v,a),roof(v,b),T,c);
      bar(P,T,i==0?.246:.084,i==0?ivory*.86f:c*1.83f,3);
     }
     bar(roof(u,0),roof(v,0),.163f,gold*1.08f);
    }
   }
  }
  bar({0,51.5,-8.7},{0,56.8,-8.7},.64f,brass*2,12);
  disk({0,53.72,-7.83},1.37,sun*.87f);dotlight({0,55.05,-7.79},sun*1.31f,3.5f);
 }
 trace(0,{{-27,35.6,1.3},{-10.57,38.9,5.6},{0,54,-6.92},{10.57,38.9,5.6},{27,35.6,1.3},{22.8,27.6,4.22},{38.83,22.7,2.45},{24.27,23.3,7.8},{15.46,31.89,.07},{-15.46,31.89,.07},{-24.27,23.3,7.8},{-38.83,22.7,2.45},{-22.8,27.6,4.22}},0,.014);
 trace(1,{{-22.8,20.24,6.42},{-22.8,23.45,6.42},{-6.8,23.45,7.05},{-5,29.47,3.74},{5,29.47,3.74},{6.8,23.45,7.05},{22.8,23.45,6.42},{22.8,20.24,6.42},{3.63,20.24,6.43},{3.63,8,6.43},{-3.63,8,6.43},{-3.63,20.24,6.43}},.057,.023);
 trace(2,{{-33.5,5.61,6.5},{-33.5,8.28,6.5},{-20.94,8.28,6.5},{-20.94,19.51,6.5},{-13.2,19.51,6.5},{-13.2,8.28,6.5},{13.2,8.28,6.5},{13.2,19.51,6.5},{20.94,19.51,6.5},{20.94,8.28,6.5},{33.5,8.28,6.5},{33.5,5.61,6.5},{20.94,5.61,6.5},{20.94,3.21,10.61},{13.2,3.21,10.61},{13.2,5.61,6.5},{-13.2,5.61,6.5},{-20.94,3.21,10.61}},.126,-.052);
}
void Landmark::fortress(){
 V red{.55,.074,.026},teal{.019,.228,.168},wood{.132,.049,.026};
 if(on){
  seat(32.34,6.83,6.9,V{.264,.143,.064});
  for(int st=0;st<7;st++)slab(-6.9,2.61+st*.61,6.9,3.22+st*.61,10.28-st*.58,7,V{.37,.235,.148});
  for(int j=0;j<5;j++){
   F W=27.91f-j*1.46f,y=6.73f+j*9.21f,z=4.21f-j*.68f;
   slab(-W,y,W,y+8.65,z,17.5,red*(.74f+.059f*j));
   for(int k:{0,1,2,3})pane(-W,y+k*2.09f,W,y+(k+1)*2.09f,z+.02,red*(.61f+.18f*k),red*(.8f+.18f*k));
   for(int k=-3;k<=3;k++){
    F p=W*k*.276f;
    F h=j==0?6.14f:5.75f;
    if(j==0&&!k){archWindow(p,y,6.45,h,z+.28,{.68,.245,.097},411);continue;}
    archWindow(p,y+.76f,W*.136f,h,z+.28,wood,207+j*7+k);
    if(j==0||j==4)dotlight({p,y+.86f,z+.53f},sun*.46f,1.51);
   }
   if(j>0){
    slab(-W-.86,y-.52,W+.86,y+.28,z+2.47,18.1,wood*2.3f);
    for(int i=-21;i<=21;i++){
     F p=(W+.74f)*i/21;
     bar({p,y+.21f,z+2.46f},{p,y+1.94f,z+2.46f},.103f,red*1.88f);
    }
    for(F a:{.67f,1.59f,1.96f})bar({-W-.78f,y+a,z+2.46f},{W+.78f,y+a,z+2.46f},.117f,a>1.8?sun*.75f:red*1.85f);
   }
   tileRoof(y+7.82f,W+2.86f,z+3.37f,j<4?1.81f:9.74f,j<4?W-1.42f:14.11f,j<4?3.78f:11.63f,teal, j<4?1.63f:2.57f,60);
   if(j==4){
    for(int k:{-1,1}){
     V p={k*14.1f,y+17.96f,z-9.26f},q={k*15.9f,y+19.45f,z-9.28f};
     bar(p,q,.39,teal*1.84);bar(q,q+V{-k*.64f,.71,0},.236,sun*.8f);
    }
   }
  }
 }
 // Follow the receding walls, eave corners and roof ridge before folding in.
 Line wall={{-30.0f,6.53,8.1}};
 for(int j=0;j<5;j++){
   F W=27.91f-j*1.46f,y=6.73f+j*9.21f,z=4.21f-j*.68f;
   wall.push_back({-W,y,z+3.95f});wall.push_back({-W,y+6.99f,z+3.95f});wall.push_back({-W-2.86f,y+9.45f,z+3.11f});
   if(t>0&&on){
     F u=sm(.0f+j*.024f,.19f+j*.024f,t)*(1-sm(.31f,.64f,t));
     if(u>.004f){
       for(int i=-16;i<16;i++){
         F a=i/16.f,b=(i+1)/16.f;
         auto corner=[&](F p){return V{(W+2.87f)*p,y+7.86f+sq(sq(p))*(j<4?1.63f:2.57f),z+3.55f};};
         bar(corner(a),corner(b),.093f,ivory*(u*1.9f));
       }
     }
   }
 }
 wall.push_back({-14.1,61.68,-6.42}); Line pts=wall;
 for(auto i=pts.rbegin();i!=pts.rend();i++)wall.push_back({-i->x,i->y,i->z});
 trace(0,wall,0,-.012);
}
