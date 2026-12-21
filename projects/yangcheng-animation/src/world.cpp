#include "raster.h"
#include "river.h"
#include "facade.h"
void Stage::draw(){
 distant();cityEnd=tris.size();waterfront();canton();
 backStart=tris.size();
 for(int i=0;i<8;i++)if(visible(Q.x[i],60))support(i);
 backEnd=tris.size();
 for(int i=0;i<8;i++)if(visible(Q.x[i],60))shape(i);
}
int main(int argc,char**argv){
 if(argc<4){cerr<<"./world width workers frames... OR ./world width workers pipe in end\n";return 1;}
 Q.load();int W=atoi(argv[1]),H=W*9/16,workers=atoi(argv[2]);omp_set_num_threads(workers);env.build();glassMap.build();
 bool stream=!strcmp(argv[3],"pipe");vector<int> ids;
 if(stream)for(int f=atoi(argv[4]);f<atoi(argv[5]);f++)ids.push_back(f);else for(int i=3;i<argc;i++)ids.push_back(atoi(argv[i]));
 double t0=omp_get_wtime();
 #pragma omp parallel
 {
  Stage s;View view;
  #pragma omp for ordered schedule(dynamic,1)
  for(int idx=0;idx<(int)ids.size();idx++){
   int i=ids[idx];s.set(i);s.draw();auto u=s.tris.size();
   view.render(s,W,H);
   #pragma omp ordered
   {
    auto seconds=omp_get_wtime()-t0;
    if(!stream||idx%30==0)fprintf(stderr,"%04d %dk faces • %.2f s • %.2f fps\n",i,int(u/1000),seconds,(idx+1)/seconds);
    if(!stream){
     string name=string("cache/f")+to_string(i)+".ppm";FILE* o=fopen(name.c_str(),"wb");
     fprintf(o,"P6\n%d %d\n255\n",W,H);fwrite(view.bytes.data(),1,view.bytes.size(),o);fclose(o);
    }else fwrite(view.bytes.data(),1,view.bytes.size(),stdout);
   }
  }
 }
 return 0;
}
