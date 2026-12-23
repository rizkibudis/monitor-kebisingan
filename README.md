#include <WiFi.h>
#include <WebServer.h>

const char* NAMA_WIFI = "Monitor-Kebisingan";
const char* PASSWORD  = "12345678";

const int PIN_SENSOR = 34;   // pin A0 sensor
const int PIN_LED    = 2;    // LED D2 di board

int ambang = 300;            // bisa diubah dari halaman web

WebServer server(80);
int level = 0;
int jumlahBising = 0;
bool bising = false;
unsigned long terakhirBising = 0;

const char HALAMAN[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="id">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Monitor Kebisingan</title>
<style>
 :root{--bg:#bfe8df;--ink:#17324d;--kulit:#fff7d6;--pipi:#ff9eb5}
 body.waspada{--bg:#ffd873}
 body.bising{--bg:#ff7a6b}
 *{box-sizing:border-box}
 body{margin:0;background:var(--bg);color:var(--ink);text-align:center;
   font-family:"Trebuchet MS",Verdana,sans-serif;transition:background .4s}
 main{max-width:420px;margin:auto;padding:16px}
 h1{font-size:20px;margin:4px 0}
 svg{width:100%;max-width:300px}
 .g{fill:none;stroke:var(--ink);stroke-width:6;stroke-linecap:round}
 #status{font-size:30px;font-weight:bold;margin:0}
 canvas{width:100%;height:110px;background:#fff;border:3px solid var(--ink);border-radius:8px}
 .angka{display:flex;justify-content:space-between;margin:12px 0}
 b{font-size:26px}
 input{width:100%;accent-color:var(--ink);height:32px}
 .m{display:none}
 body.tenang .t,body.waspada .w,body.bising .r{display:inline}
 body.bising #tokoh{animation:getar .12s infinite alternate}
 @keyframes getar{from{transform:translateX(-4px)}to{transform:translateX(4px)}}
 @media(prefers-reduced-motion:reduce){#tokoh{animation:none!important}}
</style>
</head>
<body class="tenang">
<main>
 <h1>Penjaga Suara Ruangan</h1>
 <svg viewBox="0 0 240 220" role="img" aria-label="Wajah penjaga suara">
  <circle id="gema" cx="120" cy="115" r="90" fill="#fff" opacity=".35"/>
  <g id="tokoh">
   <circle cx="120" cy="115" r="76" fill="var(--kulit)" stroke="var(--ink)" stroke-width="6"/>
   <circle cx="73" cy="134" r="11" fill="var(--pipi)"/>
   <circle cx="167" cy="134" r="11" fill="var(--pipi)"/>
   <g class="m t"><path class="g" d="M80 103q13 12 26 0M134 103q13 12 26 0M101 142q19 17 38 0"/></g>
   <g class="m w"><path class="g" d="M93 102v4M147 102v4M102 148h36"/></g>
   <g class="m r"><path class="g" d="M80 90l24 14-24 10M160 90l-24 14 24 10"/>
     <ellipse cx="120" cy="153" rx="20" ry="17" fill="var(--ink)"/></g>
  </g>
 </svg>
 <p id="status" aria-live="polite">Menyambungkan...</p>
 <div class="angka">
  <div><b id="level">0</b><br>suara sekarang</div>
  <div><b id="puncak">0</b><br>paling keras</div>
  <div><b id="jumlah">0</b><br>kali berisik</div>
 </div>
 <canvas id="grafik" width="400" height="110" aria-label="Grafik suara"></canvas>
 <p><label for="geser">Batas berisik: <strong id="batas">300</strong></label></p>
 <input id="geser" type="range" min="50" max="2000" step="10" value="300">
</main>
<script>
const $=id=>document.getElementById(id), c=$('grafik').getContext('2d');
let data=[], puncak=0, digeser=false;
$('geser').oninput=e=>{digeser=true;$('batas').textContent=e.target.value};
$('geser').onchange=async e=>{await fetch('/ambang?v='+e.target.value);digeser=false};

function gambar(batas){
  const maks=Math.max(600,batas*2,...data), y=v=>105-v/maks*100;
  c.clearRect(0,0,400,110);
  c.strokeStyle='#e5484d';c.lineWidth=2;c.setLineDash([8,6]);
  c.beginPath();c.moveTo(0,y(batas));c.lineTo(400,y(batas));c.stroke();
  c.strokeStyle='#17324d';c.lineWidth=3;c.setLineDash([]);
  c.beginPath();data.forEach((v,i)=>c.lineTo(i*5,y(v)));c.stroke();
}

async function ambil(){
  try{
    const d=await (await fetch('/data')).json();
    const mood=d.bising?'bising':d.level>d.ambang*0.6?'waspada':'tenang';
    document.body.className=mood;
    $('status').textContent={tenang:'Tenang, nyaman sekali',waspada:'Mulai ramai...',bising:'Ssst! Terlalu berisik!'}[mood];
    puncak=Math.max(puncak,d.level);
    $('level').textContent=d.level;
    $('puncak').textContent=puncak;
    $('jumlah').textContent=d.jumlah;
    $('gema').setAttribute('r',80+Math.min(30,d.level/d.ambang*25));
    if(!digeser){$('geser').value=d.ambang;$('batas').textContent=d.ambang}
    data.push(d.level);if(data.length>81)data.shift();
    gambar(d.ambang);
  }catch(e){$('status').textContent='Terputus. Cek WiFi alat.'}
  setTimeout(ambil,300);
}
ambil();
</script>
</body>
</html>
)rawliteral";

void kirimData() {
  String j = "{\"level\":" + String(level) +
             ",\"ambang\":" + String(ambang) +
             ",\"jumlah\":" + String(jumlahBising) +
             ",\"bising\":" + String(bising ? "true" : "false") + "}";
  server.send(200, "application/json", j);
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);
  WiFi.softAP(NAMA_WIFI, PASSWORD);
  server.on("/", []() { server.send_P(200, "text/html", HALAMAN); });
  server.on("/data", kirimData);
  server.on("/ambang", []() {
    if (server.hasArg("v")) ambang = constrain(server.arg("v").toInt(), 50, 2000);
    server.send(200, "text/plain", "OK");
  });
  server.begin();
  Serial.println(WiFi.softAPIP());
}

void loop() {
  server.handleClient();

  // ukur selisih suara tertinggi dan terendah selama 40 ms
  int tinggi = 0, rendah = 4095;
  unsigned long mulai = millis();
  while (millis() - mulai < 40) {
    int v = analogRead(PIN_SENSOR);
    tinggi = max(tinggi, v);
    rendah = min(rendah, v);
  }
  level = tinggi - rendah;

  if (level > ambang) {
    if (!bising) jumlahBising++;
    bising = true;
    terakhirBising = millis();
  } else if (millis() - terakhirBising > 1500) {
    bising = false;
  }
  digitalWrite(PIN_LED, bising);
}
