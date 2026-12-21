#define main render_film
#include "world.cpp"
#undef main
#include "outline.h"
// Verify isolation on every frame prior to the cue, regardless of visibility.
int main(){
 Q.load(); Stage s; int pre=0, paths=0;
 for(int n=0;n<8;n++){
  int cue=int(Q.beat[n])-37,first=-1;
  for(int f=0;f<=cue;f++){
   s.set(f); s.shape(n);
   if(!s.tris.empty() || !s.skins.empty() || !s.lights.empty())throw runtime_error("premature glyph");
   pre++;
  }
  s.set(cue); s.support(n); auto count=s.tris.size();
  if(count<6)throw runtime_error("missing waterfront building");
  s.shape(n); if(s.tris.size()!=count)throw runtime_error("premature contours");
  for(int f=cue+1;f<cue+96;f++){
   s.set(f);s.support(n);
   auto buildings=s.tris.size();s.shape(n);
   if(first<0&&s.tris.size()>buildings)first=f;
  }
  if(first<0)throw runtime_error("missing cue");
  s.set(1270); s.support(n);
  if(!s.tris.empty()||!s.lights.empty())throw runtime_error("building retained");
  s.shape(n); if(s.tris.empty()||s.skins.empty())throw runtime_error("missing final character");
  paths+=s.capture[n].size();
  printf("Block %d | architecture %zu triangles | first trace f%d | settled %zu contours\n",n+1,count,first,s.capture[n].size());
 }
 printf("%d pre-cue tests passed. %d contours.\n",pre,paths);
 // Compare the actual first view rendered twice, with and without target data.
 omp_set_num_threads(2);env.build();glassMap.build();
 View a,b;
 for(int f : {0,20,87,124}){
  s.set(f);s.draw();a.render(s,960,540);
  s.mute=true;
  s.set(f);s.draw();b.render(s,960,540);
  s.mute=false;
  if(a.bytes!=b.bytes)throw runtime_error("raster mismatch");
  printf("f%d all RGB bytes identical with all glyph paths removed\n",f);
 }
 if(paths!=40)throw runtime_error("check contour count");artwork();
}
