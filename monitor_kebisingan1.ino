#include <WiFi.h>
#include <WebServer.h>

const char* NAMA_WIFI = "Monitor-Kebisingan";
const char* PASSWORD  = "12345678";

const int PIN_SENSOR = 34;   // pin A0 sensor
const int PIN_LED    = 2;    // LED D2 di board

int ambang = 300;            // sesuaikan setelah dites (0-4095)

WebServer server(80);
int level = 0;
int jumlahBising = 0;
bool bising = false;
unsigned long terakhirBising = 0;

const char HALAMAN[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Monitor Kebisingan</title>
<style>
  body{font-family:sans-serif;text-align:center;padding:20px;background:#fff;color:#222}
  #level{font-size:64px;margin:10px}
  #status{font-size:28px;font-weight:bold}
  meter{width:90%;height:30px}
</style>
</head>
<body>
  <h2>Monitor Kebisingan Ruangan</h2>
  <div id="level">0</div>
  <meter id="bar" min="0" max="2000" value="0"></meter>
  <p id="status">-</p>
  <p>Jumlah kejadian bising: <b id="jumlah">0</b></p>
<script>
async function update(){
  try{
    const d = await (await fetch('/data')).json();
    document.getElementById('level').textContent = d.level;
    document.getElementById('bar').value = d.level;
    const s = document.getElementById('status');
    s.textContent = d.bising ? 'BERISIK!' : 'Tenang';
    s.style.color = d.bising ? 'red' : 'green';
    document.getElementById('jumlah').textContent = d.jumlah;
  }catch(e){
    document.getElementById('status').textContent = 'Terputus';
  }
  setTimeout(update, 500);
}
update();
</script>
</body>
</html>
)rawliteral";

// Ukur selisih sinyal tertinggi dan terendah selama 50 ms
int bacaSuara() {
  int maks = 0, mins = 4095;
  unsigned long mulai = millis();
  while (millis() - mulai < 50) {
    int nilai = analogRead(PIN_SENSOR);
    maks = max(maks, nilai);
    mins = min(mins, nilai);
  }
  return maks - mins;
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);

  WiFi.softAP(NAMA_WIFI, PASSWORD);
  server.on("/", []() { server.send_P(200, "text/html", HALAMAN); });
  server.on("/data", []() {
    String json = "{\"level\":" + String(level) +
                  ",\"bising\":" + String(bising ? "true" : "false") +
                  ",\"jumlah\":" + String(jumlahBising) + "}";
    server.send(200, "application/json", json);
  });
  server.begin();

  Serial.print("Buka di browser: http://");
  Serial.println(WiFi.softAPIP());
}

void loop() {
  server.handleClient();
  level = bacaSuara();

  if (level > ambang) {
    if (!bising) jumlahBising++;
    bising = true;
    terakhirBising = millis();
  } else if (millis() - terakhirBising > 2000) {
    bising = false;   // tahan status 2 detik supaya terbaca
  }

  digitalWrite(PIN_LED, bising);
  Serial.println(level);
}
