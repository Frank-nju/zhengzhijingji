const fs=require('fs'),exec=require('child_process').execFileSync;
const names=['广州圆大厦','粤海关旧址','广州大剧院','珠江新城东西塔','中山纪念堂','猎德大桥','镇海楼','海心沙帆屏'];
const desc=['金环的下弧收成卧钩','钟面化点，长廊延成走之底','小砾石的折面化作三撇','西塔分出「云」，东塔折成「力」','蓝瓦屋脊向两边舒展','桥面拉长，桥塔立起右竖','五层檐角内收，楼脊成峰','左帆分三点，波光穿过右半边'];
const root=process.argv[2]||'delivery';
fs.mkdirSync(root,{recursive:true});
let W=1760,H=2472;
let s='<svg xmlns="http://www.w3.org/2000/svg" xmlns:xlink="http://www.w3.org/1999/xlink" width="'+W+'" height="'+H+'" viewBox="0 0 '+W+' '+H+'"><rect width="100%" height="100%" fill="#0b1625"/>';
const gold='#edc380',pale='#f4ead7',dim='#aebfd0',edge='#3b495a';
const txt=(x,y,t,size,c,style='')=>s+='<text x="'+x+'" y="'+y+'" font-family="Noto Sans CJK SC" font-size="'+size+'" fill="'+c+'" '+style+'>'+t+'</text>';
const rule=(x,y,x2,y2,c,w=1)=>s+='<path d="M'+x+','+y+' L'+x2+','+y2+'" stroke="'+c+'" stroke-width="'+w+'"/>';
const serif='style="font-family:Noto Serif CJK SC;font-weight:700"';
txt(58,63,'寻影广州',25,gold,'letter-spacing="6"');rule(222,54,301,54,gold);txt(327,63,'建筑与字形',25,dim,'letter-spacing="4"');
txt(54,157,'羊城入画',78,pale,serif+' letter-spacing="9"');
const slogan=fs.readFileSync('letters/心随影动_奔赴山海_金线.svg','utf8');
s+='<g transform="translate(889,51) scale(1.26)">'+slogan.slice(slogan.indexOf('<defs>'),slogan.indexOf('</svg>'))+'</g>';
rule(60,201,1700,201,edge,2);
for(let n=0;n<8;n++){
 const x=60+n%2*842,y=201+Math.floor(n/2)*546;
 const left=x+396+3;
 txt(x,y+56,'0'+(n+1),29,gold,'style="font-family:DejaVu Serif"');
 txt(x+68,y+56,names[n],36,pale,serif);
 txt(x+798,y+54,desc[n],24,dim,'text-anchor="end"');
 for(let j=0;j<2;j++){
  const f=j?64:11,w=396,h=452;
  let b=exec('convert',['cache/step'+f+'.ppm','-crop',w+'x'+h+'+'+(400*(n%4))+'+'+(468*Math.floor(n/4)+5),'+repage','png:-'],{maxBuffer:3000000});
  s+='<image width="'+w+'" height="'+h+'" x="'+(x+402*j)+'" y="'+(y+78)+'" xlink:href="data:image/png;base64,'+b.toString('base64')+'"/>';
 }
 const mid=y+304;
 s+='<circle cx="'+left+'" cy="'+mid+'" r="22" stroke="#536074" fill="#0b1625"/>';
 s+='<path d="M'+(left-11)+' '+mid+'h21m-8 -8l8 8 -8 8" fill="none" stroke="'+gold+'" stroke-width="2"/>';
}
rule(60,2400,1700,2400,edge,2);
txt(60,2447,'广州塔留在两句之间。地标按字序排列，位置和比例经过调整。',24,dim);
txt(1700,2447,'心随影动　奔赴山海',24,gold,'text-anchor="end" letter-spacing="5"');
s+='</svg>';
fs.writeFileSync('cache/plate.svg',s);
exec('inkscape',['cache/plate.svg','-o','cache/plate.png']);
exec('convert',['cache/plate.png','-sampling-factor','4:4:4','-quality','96',root+'/羊城入画_八组原型.jpg']);
