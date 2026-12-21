// Read the established 40 hollow outlines as curves, in local coordinates.
const {beats,FRAMES}=require('./score.js'),fs=require('fs');
const x0=[-246.5,-180,-114.5,-49.5,50,115.5,181.5,247];
const blocks=[-274,-197,-119,-49,56,139,217,284];
const data=[FRAMES,...beats,...blocks],svg=fs.readFileSync('src/ink.svg','utf8');
const G=[...svg.matchAll(/<g id="word-(\d)"([\s\S]*?)<\/g>/g)];
if(G.length!=8)throw Error('missing words');
for(let [,k,text] of G){
 let paths=[...text.matchAll(/<path d="M ([^"]+)Z"/g)];data.push(paths.length);
 for(let [,raw] of paths){
  let P=raw.trim().split(/\s+/).map(x=>x.split(',').map(Number));data.push(P.length);
  for(let [x,y]of P)data.push(x-287-x0[k-1],87.5-y);
 }
}
fs.writeFileSync('cache/blocks.bin',Buffer.from(new Float32Array(data).buffer));
