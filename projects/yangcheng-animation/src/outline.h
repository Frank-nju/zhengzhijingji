#pragma once
#include <filesystem>
// Each outline is exported from the 3D knot field, viewed straight on.
// No text, raster images or installed typeface are needed in the SVG.
void artwork(){
 Stage s;s.set(1285);
 for(int n=0;n<8;n++)s.support(n);
 filesystem::create_directories("letters");
 string name[8]={"心","随","影","动","奔","赴","山","海"};
 auto sheet=[&](string file,int from,int to,bool black){
   ofstream o("letters/"+file+".svg");if(!o)throw runtime_error("cannot open SVG");
   int W=from==to?82:654;
   float dx=from==to?41-Q.x[from]:322;
   o<<"<svg xmlns=\"http://www.w3.org/2000/svg\" width=\""<<W*8<<"\" height=\"736\" viewBox=\"0 0 "<<W<<" 92\">\n<title>";
   for(int i=from;i<=to;i++)o<<name[i];
   o<<"</title>\n";
   if(!black)o<<"<defs><linearGradient id=\"tide\" gradientUnits=\"userSpaceOnUse\" x1=\"0\" x2=\"0\" y1=\"5\" y2=\"87\"><stop stop-color=\"#f0bf73\"/><stop offset=\".32\" stop-color=\"#fff1bd\"/><stop offset=\".68\" stop-color=\"#f0cd96\"/><stop offset=\"1\" stop-color=\"#bce0ed\"/></linearGradient></defs>\n";
   o<<fixed<<setprecision(3);
   for(int n=from;n<=to;n++){
     o<<"<g id=\"word-"<<(n+1)<<"\" fill=\"none\" stroke=\""<<(black?"#0d1d2a":"url(#tide)")<<"\" stroke-width=\"1.06\" stroke-linejoin=\"round\" stroke-linecap=\"round\"><title>"<<name[n]<<"</title>\n";
     for(auto &c:s.capture[n]){
      o<<"<path d=\"M ";for(auto p:c.ink)o<<p.x+dx<<","<<87.5-p.y<<" ";o<<"Z\"/>\n";
     }
     o<<"</g>\n";
   }
   o<<"</svg>\n";
 };
 sheet("心随影动_奔赴山海_金线",0,7,false);
 sheet("心随影动_奔赴山海_墨线",0,7,true);
 for(int n=0;n<8;n++)sheet(to_string(n+1)+"_"+name[n],n,n,false);
}
