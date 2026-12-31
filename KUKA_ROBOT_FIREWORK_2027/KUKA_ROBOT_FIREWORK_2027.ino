#include <WiFi.h>
#include <WebServer.h>
#include <Adafruit_NeoPixel.h>

// =========================================
// FIREWORK 2027 - V5 NEON FESTIVAL
// LIFEHACKSTOGO
// =========================================

#define IN1 16
#define IN2 17
#define IN3 18
#define IN4 19

#define HEAD_RED 25
#define HEAD_GREEN 27

#define LED_PIN 26
#define LED_COUNT 43

Adafruit_NeoPixel strip(
  LED_COUNT,
  LED_PIN,
  NEO_GRBW + NEO_KHZ800
);

WebServer server(80);

const char* ssid = "FIREWORK-2027";
const char* password = "20272027";

// =========================================
// MOTOR PARAMETERS
// =========================================

const int motorPins[4] = {
  IN1, IN2, IN3, IN4
};

const byte sequence[4][4] = {
  {1, 0, 1, 0},
  {0, 1, 1, 0},
  {0, 1, 0, 1},
  {1, 0, 0, 1}
};

const int maxSteps = 33;

int motorStep = 0;
int position = 0;
int direction = 1;
int accelerationSteps = 0;

bool motorActive = false;
bool motorEnabled = false;

unsigned long lastStep = 0;
unsigned long lastLED = 0;
unsigned long startTime = 0;
unsigned long pauseUntil = 0;

bool running = false;
bool finished = false;

int brightness = 51;
int musicMode = 2;
int bpm = 128;

// =========================================
// NEON WEB INTERFACE
// =========================================

const char webpage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>

<meta name="viewport"
content="width=device-width,initial-scale=1">

<title>FIREWORK 2027</title>

<style>

:root{
 --pink:#ff00cc;
 --cyan:#00eeff;
 --green:#00ff88;
 --gold:#ffcc33;
 --purple:#9944ff;
}

*{
 box-sizing:border-box;
}

body{
 margin:0;
 background:
 radial-gradient(
 ellipse at top,
 #310c50 0%,
 #0c051b 45%,
 #030309 100%
 );
 color:white;
 font-family:Arial,sans-serif;
 text-align:center;
 min-height:100dvh;
}

.container{
 max-width:650px;
 margin:auto;
 padding:8px;
}

.brand{
 color:#d5aaff;
 font-size:10px;
 letter-spacing:5px;
}

h1{
 margin:5px 0;
 font-size:clamp(25px,8vw,46px);
 color:#ff8ce8;
 text-shadow:
 0 0 5px #ff00cc,
 0 0 15px #ff00cc,
 0 0 30px #ff00cc;
}

.subtitle{
 color:#ff9922;
 letter-spacing:3px;
 font-size:12px;
 font-weight:bold;
}

.stage{
 position:relative;
 height:clamp(160px,29dvh,250px);
 margin:5px 0;
 overflow:hidden;
}

canvas{
 position:absolute;
 inset:0;
 width:100%;
 height:100%;
}

.ring{
 position:absolute;
 left:50%;
 top:50%;
 transform:translate(-50%,-50%);
 width:clamp(145px,42vw,210px);
 aspect-ratio:1;
 border-radius:50%;
 display:flex;
 align-items:center;
 justify-content:center;
 flex-direction:column;
 background:#080518e8;
 border:2px solid var(--cyan);
 box-shadow:
 0 0 12px var(--cyan),
 inset 0 0 20px #005566;
}

.ring:before{
 content:"";
 position:absolute;
 inset:-9px;
 border-radius:50%;
 border:3px dashed var(--pink);
 animation:rotate 8s linear infinite;
 box-shadow:0 0 12px var(--pink);
}

@keyframes rotate{
 to{transform:rotate(360deg);}
}

#count{
 font-size:clamp(45px,15vw,80px);
 font-weight:bold;
 color:var(--cyan);
 text-shadow:0 0 20px var(--cyan);
 line-height:1;
}

#ringText{
 color:#c0eeff;
 font-size:10px;
 letter-spacing:2px;
 margin-bottom:8px;
}

.headlights{
 display:flex;
 gap:22px;
 margin-top:10px;
}

.lamp{
 width:13px;
 height:13px;
 border-radius:50%;
 background:#29202f;
}

.redOn{
 background:#ff2222;
 box-shadow:0 0 15px #ff2222;
}

.greenOn{
 background:#00ff55;
 box-shadow:0 0 15px #00ff55;
}

#status{
 color:var(--gold);
 font-weight:bold;
 font-size:17px;
 text-shadow:0 0 12px #ff9900;
 margin:8px 0;
}

#equalizer{
 display:flex;
 align-items:flex-end;
 justify-content:center;
 gap:3px;
 height:38px;
 margin:4px 0;
}

.eq{
 flex:1;
 max-width:9px;
 border-radius:3px;
 min-height:3px;
}

.instruments{
 display:grid;
 grid-template-columns:repeat(3,1fr);
 gap:6px;
 margin:8px 0;
}

.instrument{
 border:1px solid var(--cyan);
 border-radius:10px;
 background:#09091b;
 padding:7px 2px;
 box-shadow:0 0 8px #00eeff55;
}

.instrument:nth-child(2){
 border-color:var(--pink);
 box-shadow:0 0 8px #ff00cc55;
}

.instrument:nth-child(3){
 border-color:var(--green);
 box-shadow:0 0 8px #00ff8855;
}

.instrument small{
 display:block;
 color:#aaaac5;
 font-size:10px;
}

.instrument strong{
 display:block;
 color:var(--cyan);
 font-size:18px;
 margin-top:3px;
}

.instrument:nth-child(2) strong{
 color:var(--pink);
}

.instrument:nth-child(3) strong{
 color:var(--green);
}

.musicTitle{
 color:#d8b8ff;
 font-size:11px;
 letter-spacing:2px;
 margin:8px 0 5px;
}

.musicGrid{
 display:grid;
 grid-template-columns:repeat(3,1fr);
 gap:6px;
}

.track{
 background:#140c25;
 color:#c6b8dd;
 border:1px solid #553377;
 border-radius:9px;
 padding:8px 2px;
 font-size:11px;
 font-weight:bold;
}

.track.selected{
 color:#ff8ce8;
 border-color:var(--pink);
 box-shadow:
 0 0 10px var(--pink),
 inset 0 0 10px #ff00cc22;
}

.track small{
 display:block;
 font-size:9px;
 margin-top:3px;
}

#fileArea{
 display:none;
 margin:6px;
 font-size:11px;
 color:#ff88dd;
}

#fileArea input{
 max-width:100%;
 color:white;
 font-size:11px;
}

.controls{
 display:grid;
 grid-template-columns:1fr 1fr;
 gap:8px;
 margin:9px 0;
}

.control{
 border-radius:10px;
 padding:13px 3px;
 font-weight:bold;
 font-size:14px;
}

.start{
 color:var(--green);
 background:#003c26;
 border:1px solid var(--green);
 box-shadow:0 0 12px #00ff8855;
}

.stop{
 color:#ff5577;
 background:#400b20;
 border:1px solid #ff2255;
 box-shadow:0 0 12px #ff225555;
}

.settings{
 display:flex;
 align-items:center;
 justify-content:space-between;
 font-size:11px;
 color:#d8c6ef;
 margin:7px 0;
}

input[type=range]{
 width:42%;
 accent-color:var(--pink);
}

input[type=checkbox]{
 accent-color:var(--green);
}

.progress{
 height:5px;
 background:#28143c;
 border-radius:5px;
 overflow:hidden;
 margin-top:8px;
}

#bar{
 width:0%;
 height:100%;
 background:linear-gradient(
 90deg,#00eeff,#ff00cc,#ffcc00
 );
}

.finale h1{
 color:#ffe477;
 text-shadow:
 0 0 8px #ffcc00,
 0 0 30px #ff9900;
}

.finale .ring{
 border-color:var(--gold);
 box-shadow:0 0 25px #ffbb00;
}

</style>
</head>

<body>

<div class="container">

<div class="brand">
 LIFEHACKSTOGO
</div>

<h1>FIREWORK 2027</h1>

<div class="subtitle">
 KUKA NEON FESTIVAL
</div>

<div class="stage">

 <canvas id="canvas"></canvas>

 <div class="ring">

  <div id="ringText">
   SYSTEM READY
  </div>

  <div id="count">10</div>

  <div class="headlights">
   <div class="lamp" id="red"></div>
   <div class="lamp greenOn"
        id="green"></div>
  </div>

 </div>
</div>

<div id="status">
 READY TO PARTY
</div>

<div id="equalizer"></div>

<div class="instruments">

 <div class="instrument">
  <small>MOTOR</small>
  <strong id="motor">OFF</strong>
 </div>

 <div class="instrument">
  <small>MUSIC</small>
  <strong id="bpm">128 BPM</strong>
 </div>

 <div class="instrument">
  <small>RGBW</small>
  <strong>43 LED</strong>
 </div>

</div>

<div class="musicTitle">
 SELECT YOUR MUSIC
</div>

<div class="musicGrid">

 <button class="track"
 id="track1"
 onclick="selectMusic(1)">
  NEON CITY
  <small>MP3 / SYNTHWAVE</small>
 </button>

 <button class="track selected"
 id="track2"
 onclick="selectMusic(2)">
  ROBOT DANCE
  <small>128 BPM</small>
 </button>

 <button class="track"
 id="track3"
 onclick="selectMusic(3)">
  FIREWORK PARTY
  <small>140 BPM</small>
 </button>

</div>

<div id="fileArea">

 <input type="file"
 id="mp3File"
 accept="audio/*">

 <div style="margin-top:5px">
  BPM:
  <input type="number"
   id="mp3Bpm"
   min="60" max="180"
   value="120"
   style="width:55px">
  START:
  <input type="number"
   id="mp3Offset"
   min="0" value="0"
   style="width:45px"> s
 </div>

</div>

<div class="controls">

 <button class="control start"
 onclick="startShow()">
  START SHOW
 </button>

 <button class="control stop"
 onclick="stopShow()">
  STOP / RESET
 </button>

</div>

<div class="settings">

 <label>
  <input type="checkbox"
   id="motorEnable">
  MOTOR
 </label>

 <span>BRIGHTNESS</span>

 <input type="range"
 min="5" max="25" value="20"
 oninput="setBrightness(this.value)">

 <span id="brightness">20%</span>

</div>

<div class="progress">
 <div id="bar"></div>
</div>

</div>

<audio id="mp3" preload="auto"></audio>

<script>

// =========================================
// VARIABLES
// =========================================

let audio;
let master;
let analyser;
let spectrum;

let mode=2;
let bpm=128;

let elapsed=0;
let running=false;
let finished=false;

let lastNote=-1;
let finalPlayed=false;
let mp3Started=false;
let mp3URL=null;

let particles=[];
let busy=false;
let starting=false;

const mp3=document.getElementById('mp3');

// =========================================
// MUSIC SELECTION
// =========================================

function selectMusic(n){

 if(running||starting)return;

 mode=n;

 bpm=n===1?120:n===2?128:140;

 for(let i=1;i<=3;i++){

  document.getElementById(
   'track'+i
  ).classList.toggle(
   'selected',i===n
  );
 }

 document.getElementById(
  'fileArea'
 ).style.display=
  n===1?'block':'none';

 document.getElementById(
  'bpm'
 ).innerText=bpm+' BPM';
}

document.getElementById(
 'mp3File'
).addEventListener('change',function(){

 if(running||starting)return;

 if(this.files.length){

  if(mp3URL){
   URL.revokeObjectURL(mp3URL);
  }

  mp3URL=URL.createObjectURL(
   this.files[0]
  );

  mp3.src=mp3URL;
  mp3.load();
 }
});

// =========================================
// AUDIO ENGINE
// =========================================

async function initAudio(){

 if(!audio){

  audio=new (
   window.AudioContext ||
   window.webkitAudioContext
  )();

  master=audio.createGain();

  analyser=audio.createAnalyser();
  analyser.fftSize=128;

  spectrum=new Uint8Array(
   analyser.frequencyBinCount
  );

  const compressor=
   audio.createDynamicsCompressor();

  const media=
   audio.createMediaElementSource(mp3);

  media.connect(master);

  master.connect(compressor);
  compressor.connect(analyser);
  analyser.connect(audio.destination);
 }

 await audio.resume();

 master.gain.value=0.85;
}

function freq(note){

 return 440*Math.pow(
  2,(note-69)/12
 );
}

// =========================================
// SYNTHESIZER
// =========================================

function synth(
 note,duration,volume,type,cutoff=3000
){

 if(!audio||
 audio.state!=='running')return;

 let osc=audio.createOscillator();
 let gain=audio.createGain();
 let filter=audio.createBiquadFilter();

 let t=audio.currentTime;

 osc.type=type;
 osc.frequency.value=freq(note);

 filter.type='lowpass';
 filter.frequency.value=cutoff;

 gain.gain.setValueAtTime(0.001,t);

 gain.gain.exponentialRampToValueAtTime(
  volume,t+0.008
 );

 gain.gain.exponentialRampToValueAtTime(
  0.001,t+duration
 );

 osc.connect(filter);
 filter.connect(gain);
 gain.connect(master);

 osc.start(t);
 osc.stop(t+duration+0.02);
}

// =========================================
// POWERFUL KICK DRUM
// =========================================

function kick(volume=0.35){

 let osc=audio.createOscillator();
 let gain=audio.createGain();

 let t=audio.currentTime;

 osc.type='sine';

 osc.frequency.setValueAtTime(160,t);

 osc.frequency.exponentialRampToValueAtTime(
  42,t+0.12
 );

 gain.gain.setValueAtTime(volume,t);

 gain.gain.exponentialRampToValueAtTime(
  0.001,t+0.30
 );

 osc.connect(gain);
 gain.connect(master);

 osc.start(t);
 osc.stop(t+0.32);
}

// =========================================
// HI-HAT AND SNARE
// =========================================

function noiseDrum(
 duration,volume,frequency
){

 let length=Math.floor(
  audio.sampleRate*duration
 );

 let buffer=audio.createBuffer(
  1,length,audio.sampleRate
 );

 let data=buffer.getChannelData(0);

 for(let i=0;i<length;i++){

  data[i]=(Math.random()*2-1)*
   Math.pow(1-i/length,2);
 }

 let source=audio.createBufferSource();
 let filter=audio.createBiquadFilter();
 let gain=audio.createGain();

 source.buffer=buffer;

 filter.type='highpass';
 filter.frequency.value=frequency;

 gain.gain.value=volume;

 source.connect(filter);
 filter.connect(gain);
 gain.connect(master);

 source.start();
}

// =========================================
// ORIGINAL MUSIC 2 - ROBOT DANCE
// =========================================

const robotMelody=[
 72,72,75,79,77,75,72,70,
 68,72,75,80,79,75,72,75,
 70,70,74,77,81,77,74,72,
 67,71,74,79,77,74,71,74
];

const robotChords=[
 [60,63,67],
 [56,60,63],
 [58,62,65],
 [55,59,62]
];

// =========================================
// ORIGINAL MUSIC 3 - FIREWORK PARTY
// =========================================

const partyMelody=[
 76,79,84,79,76,79,81,84,
 81,84,88,84,81,79,76,72,
 77,81,84,81,77,81,86,84,
 79,83,86,91,86,83,79,83
];

const partyChords=[
 [60,64,67],
 [57,60,64],
 [53,57,60],
 [55,59,62]
];

// =========================================
// DANCE MUSIC
// =========================================

function danceMusic(step,time){

 if(!audio||
 audio.state!=='running')return;

 const beat=60/bpm;

 const drop=time>=23000;

 const melody=mode===2?
  robotMelody:partyMelody;

 const chords=mode===2?
  robotChords:partyChords;

 const chord=chords[
  Math.floor(step/8)%4
 ];

 // FOUR ON THE FLOOR

 if(step%2===0){

  kick(drop?0.48:0.35);
 }

 // HI-HAT ON OFFBEAT

 if(step%2===1){

  noiseDrum(
   0.075,
   drop?0.13:0.08,
   6500
  );
 }

 // SNARE

 if(step%4===2){

  noiseDrum(
   0.17,
   drop?0.22:0.14,
   1200
  );
 }

 // PUNCHY BASS

 synth(
  chord[0]-24,
  beat*0.42,
  drop?0.20:0.13,
  'sawtooth',
  drop?650:400
 );

 // MAIN MELODY

 let note=melody[
  step%melody.length
 ];

 synth(
  note,
  beat*0.45,
  drop?0.085:0.055,
  'sawtooth',
  drop?5000:2300
 );

 // ADDITIONAL LEAD

 if(drop){

  synth(
   note+12,
   beat*0.42,
   0.035,
   'triangle',
   7000
  );
 }

 // CHORD STABS

 if(step%4===0){

  chord.forEach(n=>{

   synth(
    n,
    beat*1.6,
    drop?0.055:0.035,
    'sawtooth',
    drop?3000:1500
   );
  });
 }

 // EXTRA PERCUSSION IN FINALE

 if(drop&&step%2===1){

  synth(
   chord[0]-12,
   beat*0.2,
   0.07,
   'square',
   900
  );
 }
}

// =========================================
// COUNTDOWN SOUND
// =========================================

function countdownSound(n){

 synth(
  36+n,
  0.65,
  0.20,
  'sine',
  1000
 );

 synth(
  60+n,
  0.22,
  0.07,
  'triangle'
 );

 if(n>=7){

  kick(0.30);

  noiseDrum(
   0.18,0.10,3000
  );
 }
}

// =========================================
// FINAL CHORD
// =========================================

function finalChord(){

 if(!audio||
 audio.state!=='running')return;

 let notes=mode===2?
  [48,60,63,67,72,75,79,84]:
  [48,60,64,67,72,76,79,84];

 notes.forEach(n=>{

  synth(
   n,1.8,0.055,
   'triangle',5000
  );
 });

 kick(0.40);
}

// =========================================
// START AND STOP
// =========================================

async function startShow(){

 if(starting||running)return;

 if(mode===1&&!mp3URL){

  alert("Please select your MP3 file.");
  return;
 }

 starting=true;

 try{

  await initAudio();

  lastNote=-1;
  finalPlayed=false;
  mp3Started=false;
  particles=[];

  if(mode===1){

   bpm=Math.max(
    60,Math.min(
     180,
     Number(document.getElementById(
      'mp3Bpm'
     ).value)||120
    )
   );

   let offset=Math.max(
    0,
    Number(document.getElementById(
     'mp3Offset'
    ).value)||0
   );

   if(!Number.isFinite(mp3.duration)||
      offset+25>mp3.duration){

    alert(
     "Select an MP3 with at least "+
     "25 seconds after the start position."
    );

    return;
   }

   // Unlock smartphone audio playback

   await mp3.play();

   mp3.pause();
   mp3.currentTime=offset;
  }

  document.getElementById(
   'bpm'
  ).innerText=bpm+' BPM';

  let motor=document.getElementById(
   'motorEnable'
  ).checked?1:0;

  let response=await fetch(
   '/start?motor='+motor+
   '&music='+mode+
   '&bpm='+bpm
  );

  if(!response.ok){
   throw new Error("START FAILED");
  }

  running=true;
  finished=false;

 }catch(e){

  alert("START ERROR: "+e.message);

 }finally{

  starting=false;
 }
}

async function stopShow(){

 mp3.pause();

 if(master){
  master.gain.value=0;
 }

 if(audio){
  audio.suspend();
 }

 try{

  await fetch('/stop');

 }catch(e){

  alert("ESP32 connection interrupted.");
 }

 running=false;
 finished=false;
 elapsed=0;
 lastNote=-1;
 finalPlayed=false;
 mp3Started=false;

 particles=[];
}

function setBrightness(v){

 document.getElementById(
  'brightness'
 ).innerText=v+'%';

 fetch('/brightness?v='+v);
}

// =========================================
// STATUS UPDATE
// =========================================

async function update(){

 if(busy||starting)return;

 busy=true;

 try{

  let response=await fetch(
   '/state',
   {cache:'no-store'}
  );

  let s=await response.json();

  elapsed=s.time;
  running=s.running;
  finished=s.finished;

  let count=
   document.getElementById('count');

  let status=
   document.getElementById('status');

  let ringText=
   document.getElementById('ringText');

  document.body.classList.toggle(
   'finale',
   finished||
   (running&&elapsed>=30000)
  );

  if(finished){

   count.innerText='2027';
   count.style.color='#ffcc33';

   status.innerText='HAPPY NEW YEAR!';
   ringText.innerText='WELCOME 2027';

   if(!finalPlayed){

    mp3.pause();

    if(mode!==1){
     finalChord();
    }

    finalPlayed=true;
   }

  }else if(!running){

   count.innerText='10';
   count.style.color='#00eeff';

   status.innerText='READY TO PARTY';
   ringText.innerText='SYSTEM READY';

   mp3.pause();

  }else if(elapsed<10000){

   count.innerText=Math.ceil(
    (10000-elapsed)/1000
   );

   count.style.color=
    elapsed>=7000?
    '#ff2255':'#00eeff';

   status.innerText='COUNTDOWN';
   ringText.innerText='GET READY';

   let n=Math.floor(elapsed/1000);

   if(n!==lastNote){

    if(audio&&
     audio.state==='running'){

     countdownSound(n);
    }

    lastNote=n;
   }

  }else{

   count.innerText='2027';

   ringText.innerText='HAPPY NEW YEAR';

   if(elapsed<15000){

    status.innerText='ROCKET LAUNCH';
    count.style.color='#00eeff';

   }else if(elapsed<23000){

    status.innerText=
     'FIREWORK EXPLOSION';

    count.style.color='#ff44dd';

   }else if(elapsed<30000){

    status.innerText='KUKA PARTY MODE';
    count.style.color='#00ff88';

   }else{

    status.innerText='GRAND FINALE';
    count.style.color='#ffcc33';
   }

   if(mode===1){

    if(!mp3Started){

     mp3Started=true;

     mp3.play().catch(()=>{

      status.innerText=
       'MP3 PLAYBACK BLOCKED';
     });
    }

   }else{

    let interval=30000/bpm;

    let n=100+Math.floor(
     (elapsed-10000)/interval
    );

    if(n!==lastNote){

     danceMusic(n-100,elapsed);

     lastNote=n;
    }
   }
  }

  document.getElementById(
   'motor'
  ).innerText=
   s.motor?'ACTIVE':'OFF';

  document.getElementById(
   'red'
  ).className=
   'lamp'+(s.red?' redOn':'');

  document.getElementById(
   'green'
  ).className=
   'lamp'+(s.green?' greenOn':'');

  document.getElementById(
   'bar'
  ).style.width=
   Math.min(100,elapsed/350)+'%';

 }catch(e){

  document.getElementById(
   'status'
  ).innerText='CONNECTION LOST';

 }

 busy=false;
}

setInterval(update,70);

// =========================================
// REAL AUDIO EQUALIZER
// =========================================

const equalizer=
 document.getElementById('equalizer');

for(let i=0;i<40;i++){

 let bar=document.createElement('div');

 bar.className='eq';

 bar.style.background=
  'hsl('+(170+i*5)+',100%,55%)';

 bar.style.boxShadow=
  '0 0 5px hsl('+
  (170+i*5)+',100%,55%)';

 equalizer.appendChild(bar);
}

function animateEQ(){

 if(analyser){

  analyser.getByteFrequencyData(
   spectrum
  );
 }

 for(let i=0;i<40;i++){

  let level=3;

  if(analyser&&running){

   let index=Math.floor(
    i*spectrum.length/40
   );

   level=3+spectrum[index]/255*35;
  }

  equalizer.children[i].style.height=
   level+'px';
 }

 requestAnimationFrame(animateEQ);
}

animateEQ();

// =========================================
// ANIMATED FIREWORKS
// =========================================

const canvas=
 document.getElementById('canvas');

const ctx=canvas.getContext('2d');

function resize(){

 canvas.width=canvas.clientWidth;
 canvas.height=canvas.clientHeight;
}

window.addEventListener(
 'resize',resize
);

resize();

function explosion(){

 let x=Math.random()*canvas.width;

 let y=20+Math.random()*
  canvas.height*0.7;

 let hue=elapsed>=30000?
  45:Math.random()*360;

 let amount=elapsed>=23000?55:32;

 for(let i=0;i<amount;i++){

  let angle=Math.random()*Math.PI*2;
  let speed=0.8+Math.random()*4;

  particles.push({

   x:x,
   y:y,

   vx:Math.cos(angle)*speed,
   vy:Math.sin(angle)*speed,

   life:1,
   hue:hue
  });
 }
}

function animate(){

 ctx.fillStyle='rgba(8,4,18,0.22)';

 ctx.fillRect(
  0,0,canvas.width,canvas.height
 );

 if((running&&elapsed>=10000)
    ||finished){

  if(Math.random()<
   (elapsed>=23000?0.15:0.07)){

   explosion();
  }
 }

 particles=particles.filter(
  p=>p.life>0
 );

 for(let p of particles){

  p.x+=p.vx;
  p.y+=p.vy;

  p.vy+=0.025;
  p.life-=0.018;

  ctx.fillStyle=
   'hsla('+p.hue+
   ',100%,65%,'+p.life+')';

  ctx.shadowColor=
   'hsl('+p.hue+',100%,55%)';

  ctx.shadowBlur=8;

  ctx.beginPath();

  ctx.arc(
   p.x,p.y,1.8,0,Math.PI*2
  );

  ctx.fill();
 }

 ctx.shadowBlur=0;

 requestAnimationFrame(animate);
}

animate();

</script>
</body>
</html>
)rawliteral";

// =========================================
// MOTOR OFF
// =========================================

void motorOff() {

  for (int i = 0; i < 4; i++) {

    digitalWrite(motorPins[i], LOW);
  }

  motorActive = false;
}

// =========================================
// ORIGINAL MOTOR CONTROL
// =========================================

void updateMotor(unsigned long t) {

  if (!running ||
      !motorEnabled ||
      t < 10000 ||
      t >= 35000) {

    motorOff();
    return;
  }

  unsigned long now = millis();

  if (!motorActive) {

    for (int i = 0; i < 4; i++) {

      digitalWrite(
        motorPins[i],
        sequence[motorStep][i]
      );
    }

    motorActive = true;
    accelerationSteps = 0;

    lastStep = now;
    pauseUntil = now + 250;

    return;
  }

  if ((int32_t)(now - pauseUntil) < 0) {

    return;
  }

  int remainingSteps =
    direction > 0
    ? maxSteps - position
    : position + maxSteps;

  if (remainingSteps <= 0) {

    direction = -direction;
    accelerationSteps = 0;

    pauseUntil = now + 100;

    return;
  }

  int ramp = min(
    accelerationSteps,
    remainingSteps - 1
  );

  ramp = constrain(ramp, 0, 20);

  float factor = ramp / 20.0f;

  factor = factor * factor *
           (3.0f - 2.0f * factor);

  unsigned long interval =
    80 - (unsigned long)(65 * factor);

  if (now - lastStep < interval) {

    return;
  }

  lastStep = now;

  motorStep =
    (motorStep + direction + 4) % 4;

  for (int i = 0; i < 4; i++) {

    digitalWrite(
      motorPins[i],
      sequence[motorStep][i]
    );
  }

  position += direction;

  if (accelerationSteps < 20) {

    accelerationSteps++;
  }
}

// =========================================
// ROBOT HEAD - MUSIC SYNCHRONIZATION
// =========================================

void updateRobotHead(unsigned long t) {

  bool red = false;
  bool green = false;

  unsigned long beat = 60000UL / bpm;

  if (finished) {

    red = true;
    green = true;

  } else if (!running) {

    green = true;

  } else if (t < 7000) {

    red = (t / 500) % 2 == 0;
    green = !red;

  } else if (t < 10000) {

    red = (t / 125) % 2 == 0;
    green = !red;

  } else if (t < 23000) {

    red =
      ((t - 10000) / beat) % 2 == 0;

    green = !red;

  } else if (t < 30000) {

    red =
      ((t - 10000) / (beat / 2))
      % 2 == 0;

    green = !red;

  } else {

    red = true;
    green = true;
  }

  digitalWrite(HEAD_RED, red);
  digitalWrite(HEAD_GREEN, green);
}

// =========================================
// RGBW NEON LIGHT SHOW
// =========================================

void updateLEDs(unsigned long t) {

  if (millis() - lastLED < 40) {

    return;
  }

  lastLED = millis();

  strip.clear();

  unsigned long beat = 60000UL / bpm;

  if (finished) {

    strip.fill(
      strip.Color(255, 110, 0, 15)
    );

    strip.setPixelColor(
      random(LED_COUNT),
      strip.Color(0, 0, 0, 255)
    );

  } else if (!running) {

    strip.setPixelColor(
      0,
      strip.Color(0, 80, 0, 0)
    );

  } else if (t < 10000) {

    int count = map(
      t, 0, 10000, 0, LED_COUNT
    );

    for (int i = 0; i < count; i++) {

      if (t < 7000) {

        strip.setPixelColor(
          i,
          strip.Color(0, 30, 255, 0)
        );

      } else {

        strip.setPixelColor(
          i,
          strip.Color(255, 0, 100, 0)
        );
      }
    }

  } else if (t < 15000) {

    // NEON ROCKET

    int head = (t / 35) % LED_COUNT;

    for (int i = 0; i < 12; i++) {

      int p =
        (head - i + LED_COUNT)
        % LED_COUNT;

      int level = 255 - i * 20;

      if (musicMode == 1) {

        strip.setPixelColor(
          p,
          strip.Color(
            level, 0, level, 0
          )
        );

      } else if (musicMode == 2) {

        strip.setPixelColor(
          p,
          strip.Color(
            0, level, level, 0
          )
        );

      } else {

        strip.setPixelColor(
          p,
          strip.Color(
            level, level / 2, 0, 0
          )
        );
      }
    }

  } else if (t < 23000) {

    // BEAT CONTROLLED EXPLOSIONS

    unsigned long phase = t - 10000;

    int center =
      ((phase / (beat * 2)) * 13)
      % LED_COUNT;

    int radius =
      ((phase % (beat * 2)) * 21)
      / (beat * 2);

    uint16_t hue =
      (phase / beat) * 9500UL;

    for (int i = 0; i < LED_COUNT; i++) {

      int d = abs(i - center);

      d = min(d, LED_COUNT - d);

      if (abs(d - radius) <= 3) {

        strip.setPixelColor(
          i,
          strip.ColorHSV(
            hue, 255, 255
          )
        );
      }
    }

  } else if (t < 30000) {

    // NEON BEAT DROP

    unsigned long phase = t - 10000;

    int level = map(
      phase % beat,
      0, beat - 1,
      255, 100
    );

    for (int i = 0; i < LED_COUNT; i++) {

      uint16_t hue =
        i * 65536UL / LED_COUNT
        + t * 35UL;

      strip.setPixelColor(
        i,
        strip.ColorHSV(
          hue, 255, level
        )
      );
    }

    strip.setPixelColor(
      random(LED_COUNT),
      strip.Color(0, 0, 0, 255)
    );

  } else {

    // GOLDEN GRAND FINALE

    strip.fill(
      strip.Color(255, 110, 0, 15)
    );

    for (int i = 0; i < 3; i++) {

      strip.setPixelColor(
        random(LED_COUNT),
        strip.Color(0, 0, 0, 255)
      );
    }
  }

  strip.show();
}

// =========================================
// SETUP
// =========================================

void setup() {

  Serial.begin(115200);

  for (int i = 0; i < 4; i++) {

    pinMode(motorPins[i], OUTPUT);
  }

  motorOff();

  pinMode(HEAD_RED, OUTPUT);
  pinMode(HEAD_GREEN, OUTPUT);

  digitalWrite(HEAD_RED, LOW);
  digitalWrite(HEAD_GREEN, HIGH);

  strip.begin();
  strip.setBrightness(brightness);
  strip.clear();
  strip.show();

  WiFi.mode(WIFI_AP);

  WiFi.softAP(ssid, password);

  server.on("/", []() {

    server.send(
      200,
      "text/html",
      webpage
    );
  });

  // START SHOW

  server.on("/start", []() {

    motorOff();

    motorEnabled =
      server.arg("motor") == "1";

    musicMode = constrain(
      server.arg("music").toInt(),
      1, 3
    );

    bpm = constrain(
      server.arg("bpm").toInt(),
      60, 180
    );

    accelerationSteps = 0;

    lastStep = millis();
    pauseUntil = millis();

    startTime = millis();

    finished = false;
    running = true;

    server.send(
      200,
      "text/plain",
      "STARTED"
    );
  });

  // STOP SHOW

  server.on("/stop", []() {

    running = false;
    finished = false;
    motorEnabled = false;

    motorOff();

    strip.clear();
    strip.show();

    digitalWrite(HEAD_RED, LOW);
    digitalWrite(HEAD_GREEN, HIGH);

    server.send(
      200,
      "text/plain",
      "STOPPED"
    );
  });

  // BRIGHTNESS

  server.on("/brightness", []() {

    int percent = constrain(
      server.arg("v").toInt(),
      5, 25
    );

    brightness = map(
      percent, 0, 100, 0, 255
    );

    strip.setBrightness(brightness);

    server.send(
      200,
      "text/plain",
      "OK"
    );
  });

  // STATUS

  server.on("/state", []() {

    unsigned long t =
      finished ? 35000 :
      running ? millis() - startTime : 0;

    String json = "{\"time\":";

    json += String(t);

    json += ",\"running\":";
    json += running ? "true" : "false";

    json += ",\"finished\":";
    json += finished ? "true" : "false";

    json += ",\"motor\":";
    json += motorActive ? "true" : "false";

    json += ",\"red\":";
    json += digitalRead(HEAD_RED)
      ? "true" : "false";

    json += ",\"green\":";
    json += digitalRead(HEAD_GREEN)
      ? "true" : "false";

    json += "}";

    server.send(
      200,
      "application/json",
      json
    );
  });

  server.begin();

  Serial.println(
    "FIREWORK 2027 V5 NEON READY"
  );

  Serial.println(
    WiFi.softAPIP()
  );
}

// =========================================
// MAIN LOOP
// =========================================

void loop() {

  server.handleClient();

  unsigned long t =
    running ? millis() - startTime : 0;

  if (running && t >= 35000) {

    running = false;
    finished = true;

    motorOff();
  }

  updateMotor(t);
  updateLEDs(t);
  updateRobotHead(t);
}