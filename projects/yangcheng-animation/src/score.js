const M={sm(a,b,x){let q=Math.min(1,Math.max(0,(x-a)/(b-a)));return q*q*(3-2*q)}};
const beats=[161,286,412,537,675,800,928,1056];
const shots=beats.map((v,n)=>({n,a:v-44,morph:89,start:v-64,back:v+37,end:v+66}));
module.exports={M,beats,shots,FRAMES:1320,SECONDS:22,docked:1116};
