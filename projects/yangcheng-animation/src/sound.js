/* 原创合成声轨。时间点由分镜表提供。 */
(function(root){
const Q=typeof module!=='undefined'?require('./score.js'):root.FOCUS;
const {PI,sin,cos,exp,sqrt,min,max,round,abs,pow}=Math,TAU=2*PI,{sm}=Q.M;
function score(sr=48000){
 const N=round(sr*Q.SECONDS),L=new Float32Array(N),R=new Float32Array(N);
 let seed=19270116;
 const noise=()=>{seed=(Math.imul(seed,1664525)+1013904223)>>>0;return seed/2147483648-1};
 const add=(i,v,p)=>{L[i]+=v*sqrt(1-p);R[i]+=v*sqrt(1+p)};
 const hz=m=>440*2**((m-69)/12);
 function note(start,m,amp,d,pan=0,kind=0){
  const frequency=hz(m),j=round(start*sr),n=min(N,j+round(sr*d*(kind===2?1:3.7)));
  let air=0;
  for(let i=j;i<n;i++){
   const t=(i-j)/sr,u=t/d;
   if(kind===2){
    const a=TAU*frequency*t,env=sm(0,.31,u)*(1-sm(.46,.999,u));
    const b=sin(a)+.65*sin(1.0029*a+.73)+.32*sin(1.997*a+.176*sin(2.5*t))+.105*sin(2.992*a);
    add(i,b*amp*env,pan+.07*sin(1.18*t));continue;
   }
   const initial=kind===1?.000014:.000136;
   const a=TAU*frequency*(t+initial*(1-exp(-62*t))+.000081*sin(27*t)*sm(.073,.36,t));
   const env=(1-exp(-t*(kind===1?161:301)))*exp(-2.05*u);
   air=.63*air+.37*noise();
   let v=.75*sin(a)+.25*sin(a*1.0012+.24)+.31*sin(2.0024*a+.38)*exp(-u)+.172*sin(3.007*a)*exp(-2.1*u)+.065*sin(5.021*a+.42)*exp(-3.3*u);
   if(kind===1)v+=.094*sin(2.72*a)*exp(-2.7*u);
   add(i,amp*env*(v+.31*exp(-t*92)*air),pan);
  }
 }
 function wind(st,d,amp,tone,pan=0,slide=0){
  const j=round(st*sr),end=min(N,j+round(d*sr));let low=0,high=0,so=0,other=0;
  for(let i=j;i<end;i++){
   const u=(i-j)/(sr*d),h=tone*(.46+.66*sin(u*PI)),k=.14*h;
   low+=h*(noise()-low);high+=k*(low-high);so+=h*(low-high-so);
   other+=h*(noise()-other);
   const env=sin(PI*u)**1.78*amp;
   add(i,so*env,pan+slide*(2*u-1));L[i]+=env*other*.179;R[i]-=env*other*.179;
  }
 }
 function beat(st,f,v,dec,pan=0){
  const j=round(st*sr),end=min(N,j+round(5.7*sr*dec));
  for(let i=j;i<end;i++){
   let t=(i-j)/sr,a=TAU*f*(t+.014*(1-exp(-66*t)));
   add(i,(sin(a)+.25*sin(2.01*a)+.07*sin(3*a))*v*(1-exp(-490*t))*exp(-t/dec),pan);
  }
 }
 note(.122,50,.174,2.15,-.15);note(.48,69,.059,1.86,.13,1);note(.727,76,.037,1.69,-.24,1);
 note(.033,38,.029,2.46,-.07,2);wind(.08,1.76,.043,.047,.15,-.48);
 const bass=[38,35,31,33,35,30,31,33],tune=[62,66,69,64,71,69,66,64],answer=[69,71,76,69,78,76,74,69];
 // Two notes across the river, with the same motif answered at each district.
 note(1.04,57,.082,1.75,-.31);note(1.323,64,.048,1.92,.22,1);
 wind(.62,1.68,.052,.039,.12,.35);
 for(let i=0;i<9;i++){
  wind(i*2.36,3.1,.038,.035,-.05,i%2?.46:-.39);
  wind(i*2.36+.41,1.92,.014,.123,.24,-.26);
 }
 for(const s of Q.shots){
   const n=s.n,at=u=>(Q.beats[n]+92*(u-.5))/60,inT=at(-.23),bright=at(.68),pan=(n-3.5)/7;
   note(inT-.09,bass[n],.029,3.14,-.10,2);
   note(inT+.12,bass[n]+7,.012,2.77,.27,2);
   note(at(.041),bass[n]+12,.116,1.91,pan*.67);
   wind(inT+.29,1.27,.067,.070,.03,.46);
   note(at(.357),tune[n],.108,1.58,-.19);
   wind(at(.78),.84,.058,.106,pan*.33,.51);
   if(n===0){
    beat(at(.331),66,.121,.102,-.07);beat(at(.486),73,.076,.093,.046);
    note(at(.52),81,.038,1.26,.26,1);
   }else if(n===1){
    note(at(.45),76,.037,1.67,-.27,1);note(at(.648),81,.041,1.22,.25,1);
   }else if(n===2){
    for(let k=0;k<3;k++)note(at(.56+.083*k),[81,78,76][k],.052,1.39,.25-.19*k,1);
   }else if(n===3){
    note(at(.544),71,.049,1.26,.28);wind(at(.35),.95,.055,.102,-.24,.29);
   }else if(n===4){
    note(at(.16),47,.087,1.63,-.3);note(at(.55),74,.058,1.45,.2,1);
   }else if(n===5){
    note(at(.528),76,.052,1.56,.11,1);note(at(.701),81,.043,1.27,-.26,1);
   }else if(n===6){
    for(let k=0;k<3;k++)note(at(.34+.13*k),[55,62,69][k],[.097,.088,.074][k],1.57,(k-1)*.39);
    wind(at(.218),1.56,.064,.065,.1,-.47);
   }else if(n===7){
    wind(at(-.11),2.09,.13,.04,-.05,.49);
    note(at(.47),76,.076,1.95,.19,1);note(at(.606),81,.046,1.65,-.15,1);
   }
   note(at(.814),answer[n],.08,1.55,.16,1);
   note(at(.888),tune[n]-12,.073,1.62,-.13);
   if(n===3||n===7)note(at(.978),n===3?66:62,.056,1.86,-.29);
   note(at(1.12),tune[n],.049,1.22,pan*.91);
 }
 const end=Q.docked/60;
 wind(end-.19,1.5,.081,.05,.02,.22);
 note(end-.26,38,.031,2.59,-.09,2);
 for(let [lag,m,v,p] of [[.115,38,.154,-.08],[.305,57,.086,-.34],[.49,62,.111,.12],[.696,69,.084,-.17],[.791,74,.07,.25],[.995,81,.042,.06]])note(end+lag,m,v,2.06,p,m>=74?1:0);
 note(20.14,74,.046,1.52,-.29,1);
 note(20.32,62,.07,1.62,.27);note(20.5,69,.035,1.64,.08,1);
 const echos=[[.073,.084],[.119,.076],[.174,.061],[.233,.045],[.315,.039],[.418,.035],[.563,.031],[.742,.022],[.984,.014]].map(([d,v])=>[round(d*sr),v]);
 let peak=0;
 for(let i=0;i<N;i++){
   for(let k=0;k<echos.length;k++){
     const [off,v]=echos[k],j=i-off;
     if(j>=0){L[i]+=R[j]*v;R[i]+=L[j+round(.0033*sr)]*v}
   }
   const gain=sm(0,.064,i/sr)*(1-sm(Q.SECONDS-.666,Q.SECONDS,i/sr));
   L[i]=Math.tanh(L[i]*1.95)*gain;R[i]=Math.tanh(R[i]*1.95)*gain;
   peak=max(peak,abs(L[i]),abs(R[i]));
 }
 for(let i=0;i<N;i++){L[i]*=.825/peak;R[i]*=.825/peak}
 return {L,R,sr};
}
root.MUSIC={score};
})(typeof module!=='undefined'?module.exports:globalThis);
