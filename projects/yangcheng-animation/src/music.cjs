const {MUSIC}=require('./sound.js'),fs=require('fs');
const {L,R,sr}=MUSIC.score();
const a=Buffer.alloc(L.length*4+44);a.write('RIFF');a.writeUInt32LE(a.length-8,4);a.write('WAVEfmt ',8);a.writeUInt32LE(16,16);a.writeUInt16LE(1,20);a.writeUInt16LE(2,22);
a.writeUInt32LE(sr,24);a.writeUInt32LE(sr*4,28);a.writeUInt16LE(4,32);a.writeUInt16LE(16,34);a.write('data',36);a.writeUInt32LE(a.length-44,40);
for(let i=0;i<L.length;i++){a.writeInt16LE(Math.round(32767*L[i]),44+4*i);a.writeInt16LE(Math.round(32767*R[i]),46+4*i)}
fs.writeFileSync(process.argv[2]||'score.wav',a)
