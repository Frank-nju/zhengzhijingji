// Eight matched inspection cameras. Preserve orientation and use the same
// geometry as the film, isolating each building on its own quay.
#define main render_film
#include "world.cpp"
#undef main
int main(){
 Q.load();
 omp_set_num_threads(3);env.build();glassMap.build();
 constexpr int count=68,U=396,H=464,G=4,W=U*4+G*3,L=H*2+G;
 vector<vector<unsigned char>> out(count,vector<unsigned char>(W*L*3,12));
 #pragma omp parallel
 {
  Stage s;View v;
  #pragma omp for schedule(dynamic,1)
  for(int task=0;task<count*8;task++){
    int i=task%count,n=task/count,f=Q.beat[n]-79+int(i*2.27+.5f);
    s.set(f);
    s.cam.aim(Q.x[n],43.5f,-1.3f,241.0f,s.cam.az,s.cam.el,1.26f);
    s.distant();s.cityEnd=s.tris.size();s.waterfront();
    s.backStart=s.tris.size();s.support(n);s.backEnd=s.tris.size();s.shape(n);
    v.render(s,1024,576);
    auto pos=v.screen.px({{Q.x[n],43.5f,0},{}});int ox=roundf(pos.x)-U/2,oy=roundf(pos.y)-H/2;
    ox=clamp(ox,0,1024-U);oy=clamp(oy,0,576-H);
    for(int j=0;j<H;j++)
      memcpy(out[i].data()+3*((n/4*(H+G)+j)*W+n%4*(U+G)),v.bytes.data()+3*((oy+j)*1024+ox),U*3);
  }
 }
 for(int i : {11,35,64}){ofstream o("cache/step"+to_string(i)+".ppm",ios::binary);o<<"P6\n"<<W<<" "<<L<<"\n255\n";o.write((const char*)out[i].data(),out[i].size());}
 for(auto&img:out)fwrite(img.data(),1,img.size(),stdout);
 return 0;
}
