/**
 * @file esp8266_linefollower.ino
 * @brief Dashboard web para carrito seguidor de linea - STM32F411 via USART1
 *        v4: SIN tuning en caliente (el STM32 usa parametros fijos #define).
 *            Mapa de trayectoria reconstruido a partir de los PWM (giro real
 *            estimado por diferencia PIZQ-PDER), mas estela de recorrido.
 *
 * Pista: LINEA BLANCA sobre FONDO NEGRO.
 *
 * STM32 manda: IZQ=3456,DER=3100,PIZQ=55,PDER=72\n
 *
 * Conexion:
 *   ESP D5 (GPIO14) <- STM32 PA9  (USART1_TX)
 *   ESP D6 (GPIO12) -> STM32 PA10 (USART1_RX)  (no se usa, ya no hay SET)
 *   GND <-----------> GND
 *
 * Acceso: AP "LineFollower_Debug" / "debug1234" -> http://192.168.4.1
 */

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <SoftwareSerial.h>

/* ============================================================================
 * CONFIGURACION
 * ============================================================================ */
const char* AP_SSID = "LineFollower_Debug";
const char* AP_PASS = "debug1234";

#define STM32_RX_PIN 14
#define STM32_TX_PIN 12
#define UART_BAUD    9600

// Parametros de normalizacion (deben coincidir con los #define del STM32 v13)
#define ADC_BLANCO 3000
#define ADC_NEGRO  4000

// Rango real de PWM que manda el STM32 (VEL_RAPIDO en el firmware).
// Si subes VEL_RAPIDO en el STM32, sube tambien este numero para que
// las barras y el giro del mapa se escalen bien.
#define PWM_ESCALA 20

SoftwareSerial STM32(STM32_RX_PIN, STM32_TX_PIN);
ESP8266WebServer server(80);

/* ============================================================================
 * ESTADO GLOBAL
 * ============================================================================ */
struct CarritoState {
  uint16_t adc_izq  = 3500;
  uint16_t adc_der  = 3500;
  uint8_t  pwm_izq  = 0;
  uint8_t  pwm_der  = 0;
  uint32_t paquetes = 0;
  uint32_t ts       = 0;
  bool     valido   = false;
} estado;

String uart_buf = "";

/* ============================================================================
 * PARSER telemetria: IZQ=X,DER=X,PIZQ=X,PDER=X
 * ============================================================================ */
bool parsearLinea(const String& linea) {
  auto getVal = [&](const char* key) -> int {
    int pos = linea.indexOf(key);
    if (pos < 0) return -1;
    pos += strlen(key);
    int end = linea.indexOf(',', pos);
    String sub = (end >= 0) ? linea.substring(pos, end) : linea.substring(pos);
    sub.trim();
    return sub.toInt();
  };
  int izq  = getVal("IZQ=");
  int der  = getVal("DER=");
  int pizq = getVal("PIZQ=");
  int pder = getVal("PDER=");
  if (izq < 0 || der < 0 || pizq < 0 || pder < 0) return false;
  estado.adc_izq = (uint16_t)izq;
  estado.adc_der = (uint16_t)der;
  estado.pwm_izq = (uint8_t)constrain(pizq, 0, 99);
  estado.pwm_der = (uint8_t)constrain(pder, 0, 99);
  estado.paquetes++;
  estado.ts     = millis();
  estado.valido = true;
  return true;
}

/* ============================================================================
 * ENDPOINT /data
 * ============================================================================ */
void endpoint_data() {
  uint32_t ahora = millis();
  bool fresco = (ahora - estado.ts) < 3000;

  uint16_t rango = ADC_NEGRO - ADC_BLANCO;
  if (rango == 0) rango = 1;

  uint16_t ri = constrain(estado.adc_izq, (uint16_t)ADC_BLANCO, (uint16_t)ADC_NEGRO);
  uint16_t rd = constrain(estado.adc_der, (uint16_t)ADC_BLANCO, (uint16_t)ADC_NEGRO);
  float xi = ((float)(ADC_NEGRO - ri) / rango) * 100.0f;
  float xd = ((float)(ADC_NEGRO - rd) / rango) * 100.0f;

  // Fuzzificacion (misma particion que el STM32: negro/gris/blanco)
  auto fnegro  = [](float x){ if(x<=25) return 1.0f; if(x<50) return (50-x)/25.0f; return 0.0f; };
  auto fgris   = [](float x){ if(x>25&&x<=50) return (x-25)/25.0f; if(x>50&&x<75) return (75-x)/25.0f; return 0.0f; };
  auto fblanco = [](float x){ if(x>=75) return 1.0f; if(x>50) return (x-50)/25.0f; return 0.0f; };

  float izq_b = fblanco(xi), izq_g = fgris(xi), izq_n = fnegro(xi);
  float der_b = fblanco(xd), der_g = fgris(xd), der_n = fnegro(xd);

  // Reglas (igual que STM32)
  float R1 = min(izq_b, der_b);   // centrado
  float R2 = min(izq_b, der_n);   // va a der
  float R4 = min(izq_n, der_b);   // va a izq
  float R3 = min(izq_n, der_n);   // perdido
  float R5 = max(izq_g, der_g);   // precaucion

  // Giro estimado por diferencia de PWM (-1 = giro fuerte izq, +1 = fuerte der)
  // Se normaliza sobre PWM_ESCALA (rango real de PWM del STM32, no 99),
  // para que la diferencia se note aunque los PWM sean chicos (ej 0..20).
  int dif = (int)estado.pwm_der - (int)estado.pwm_izq;
  float giro = constrain((float)dif / (float)PWM_ESCALA, -1.0f, 1.0f);

  char json[640];
  snprintf(json, sizeof(json),
    "{"
    "\"adc_izq\":%u,\"adc_der\":%u,"
    "\"pwm_izq\":%u,\"pwm_der\":%u,"
    "\"xi\":%.1f,\"xd\":%.1f,"
    "\"izq_b\":%.3f,\"izq_g\":%.3f,\"izq_n\":%.3f,"
    "\"der_b\":%.3f,\"der_g\":%.3f,\"der_n\":%.3f,"
    "\"R1\":%.3f,\"R2\":%.3f,\"R3\":%.3f,\"R4\":%.3f,\"R5\":%.3f,"
    "\"giro\":%.3f,"
    "\"paquetes\":%lu,\"fresco\":%s,\"ms_ultimo\":%lu"
    "}",
    estado.adc_izq, estado.adc_der,
    estado.pwm_izq, estado.pwm_der,
    xi, xd,
    izq_b, izq_g, izq_n,
    der_b, der_g, der_n,
    R1, R2, R3, R4, R5,
    giro,
    estado.paquetes,
    fresco ? "true" : "false",
    fresco ? (ahora - estado.ts) : 0UL
  );

  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.send(200, "application/json", json);
}

/* ============================================================================
 * PAGINA PRINCIPAL
 * ============================================================================ */
const char HTML_DASH[] PROGMEM = R"=====(
<!DOCTYPE html>
<html lang="es">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Line Follower Debug</title>
<style>
*{margin:0;padding:0;box-sizing:border-box}
body{font-family:system-ui,sans-serif;background:#f0f2f5;color:#1a1a1a;padding:12px}
h1{font-size:17px;font-weight:600;margin-bottom:10px}
.badge{display:inline-block;font-size:11px;padding:2px 9px;border-radius:20px;margin-left:8px;vertical-align:middle}
.badge.ok{background:#d1fae5;color:#065f46}
.badge.stale{background:#fee2e2;color:#991b1b}
.badge.wait{background:#fef3c7;color:#92400e}
.grid4{display:grid;grid-template-columns:repeat(4,1fr);gap:8px;margin-bottom:10px}
.grid2{display:grid;grid-template-columns:1fr 1fr;gap:10px;margin-bottom:10px}
@media(max-width:560px){.grid4{grid-template-columns:repeat(2,1fr)}.grid2{grid-template-columns:1fr}}
.card{background:#fff;border-radius:10px;padding:12px 14px;border:1px solid #e5e7eb;margin-bottom:10px}
.mlabel{font-size:11px;color:#6b7280;margin-bottom:3px}
.mval{font-size:22px;font-weight:600;color:#111}
.munit{font-size:11px;color:#9ca3af;margin-left:2px}
.sec{font-size:11px;font-weight:600;color:#9ca3af;letter-spacing:.06em;text-transform:uppercase;margin-bottom:8px}

.smap{position:relative;width:100%;height:320px;background:#0a0a0a;border-radius:8px;overflow:hidden}
#trailCanvas{position:absolute;top:0;left:0;width:100%;height:100%}
.maplegend{display:flex;gap:14px;margin-top:5px;font-size:10px;color:#9ca3af;flex-wrap:wrap}
.maplegend b{color:#374151;font-weight:600}

.prow{display:flex;align-items:center;gap:8px;margin-bottom:7px}
.pname{font-size:12px;color:#6b7280;width:26px}
.ptrack{flex:1;height:11px;background:#f3f4f6;border-radius:5px;overflow:hidden}
.pfill{height:100%;border-radius:5px;transition:width .3s}
.pizq{background:#10b981}.pder{background:#6366f1}
.pnum{font-size:12px;font-weight:600;width:26px;text-align:right}

.giro-wrap{margin-top:10px}
.giro-bar{position:relative;height:14px;background:#f3f4f6;border-radius:7px;overflow:hidden}
.giro-center{position:absolute;left:50%;top:0;bottom:0;width:2px;background:#9ca3af;transform:translateX(-1px)}
.giro-fill{position:absolute;top:0;bottom:0;background:#f59e0b;transition:all .3s}
.giro-lbl{display:flex;justify-content:space-between;font-size:10px;color:#9ca3af;margin-top:3px}

.frow{display:flex;align-items:center;gap:6px;margin-bottom:4px}
.flabel{font-size:11px;color:#9ca3af;width:42px}
.ftrack{flex:1;height:7px;background:#f3f4f6;border-radius:3px;overflow:hidden}
.ffill{height:100%;border-radius:3px;transition:width .3s}
.fw{background:#6b7280}.fg{background:#d1d5db}.fn{background:#1f2937}
.fval{font-size:10px;color:#6b7280;width:28px;text-align:right}
.fsname{font-size:11px;font-weight:600;color:#374151;margin-bottom:5px}

.rrow{display:flex;align-items:center;gap:8px;margin-bottom:5px}
.rname{font-size:11px;color:#6b7280;flex:1}
.rtrack{width:70px;height:8px;background:#f3f4f6;border-radius:4px;overflow:hidden}
.rfill{height:100%;border-radius:4px;transition:width .3s}
.r1f{background:#10b981}.r2f{background:#ef4444}.r3f{background:#6366f1}.r4f{background:#f59e0b}.r5f{background:#a78bfa}
.rval{font-size:11px;font-weight:600;width:28px;text-align:right}

.statusbar{display:flex;align-items:center;gap:10px;margin-bottom:10px;font-size:12px;color:#6b7280}
.dot{width:8px;height:8px;border-radius:50%;background:#9ca3af}
.dot.live{background:#10b981;animation:blink 1s infinite}
.dot.dead{background:#ef4444}
@keyframes blink{0%,100%{opacity:1}50%{opacity:.4}}
.logbox{background:#111827;border-radius:8px;padding:8px 10px;font-family:monospace;font-size:10.5px;color:#6ee7b7;height:80px;overflow-y:auto;margin-top:8px}
.logline{margin-bottom:1px;white-space:nowrap}
.btn-clear{width:100%;padding:8px;background:#fff;color:#991b1b;border:1px solid #fecaca;border-radius:8px;font-size:12px;cursor:pointer;margin-top:8px}
</style>
</head>
<body>
<h1>Line Follower Debug <span class="badge wait" id="conn">conectando...</span></h1>

<div class="statusbar">
  <div class="dot" id="liveDot"></div>
  <span id="statusTxt">Esperando datos del STM32...</span>
  <span>|</span><span id="pkts">0 tramas</span>
  <span>|</span><span id="latency">—</span>
</div>

<div class="grid4">
  <div class="card"><div class="mlabel">ADC izquierdo</div><div><span class="mval" id="adcIzq">—</span><span class="munit">raw</span></div></div>
  <div class="card"><div class="mlabel">ADC derecho</div><div><span class="mval" id="adcDer">—</span><span class="munit">raw</span></div></div>
  <div class="card"><div class="mlabel">PWM izquierdo</div><div><span class="mval" id="pwmIzq">—</span><span class="munit">/20</span></div></div>
  <div class="card"><div class="mlabel">PWM derecho</div><div><span class="mval" id="pwmDer">—</span><span class="munit">/20</span></div></div>
</div>

<div class="grid2">
  <div class="card">
    <div class="sec">Trayectoria reconstruida (por PWM)</div>
    <div class="smap" id="smap"><canvas id="trailCanvas"></canvas></div>
    <div class="maplegend">
      <span><b>Linea</b>: recorrido estimado del carrito</span>
      <span><b>Color</b>: verde=recto, naranja=giro, rojo=perdido</span>
      <span style="margin-left:auto">avance hacia arriba</span>
    </div>
    <button class="btn-clear" onclick="limpiarPista()">Borrar trayectoria</button>
  </div>

  <div class="card">
    <div class="sec">Velocidad motores</div>
    <div class="prow"><span class="pname">Izq</span><div class="ptrack"><div class="pfill pizq" id="barIzq" style="width:0%"></div></div><span class="pnum" id="barIzqN">0</span></div>
    <div class="prow"><span class="pname">Der</span><div class="ptrack"><div class="pfill pder" id="barDer" style="width:0%"></div></div><span class="pnum" id="barDerN">0</span></div>

    <div class="giro-wrap">
      <div class="sec" style="margin-bottom:4px">Giro estimado (PIZQ vs PDER)</div>
      <div class="giro-bar">
        <div class="giro-fill" id="giroFill"></div>
        <div class="giro-center"></div>
      </div>
      <div class="giro-lbl"><span>◄ izquierda</span><span id="giroTxt">recto</span><span>derecha ►</span></div>
    </div>

    <div class="sec" style="margin-top:12px">Reglas difusas activas</div>
    <div class="rrow"><span class="rname">R1 centrado</span><div class="rtrack"><div class="rfill r1f" id="r1bar"></div></div><span class="rval" id="r1v">0.00</span></div>
    <div class="rrow"><span class="rname">R2 va a derecha</span><div class="rtrack"><div class="rfill r2f" id="r2bar"></div></div><span class="rval" id="r2v">0.00</span></div>
    <div class="rrow"><span class="rname">R4 va a izquierda</span><div class="rtrack"><div class="rfill r4f" id="r4bar"></div></div><span class="rval" id="r4v">0.00</span></div>
    <div class="rrow"><span class="rname">R3 perdido</span><div class="rtrack"><div class="rfill r3f" id="r3bar"></div></div><span class="rval" id="r3v">0.00</span></div>
    <div class="rrow"><span class="rname">R5 precaucion (gris)</span><div class="rtrack"><div class="rfill r5f" id="r5bar"></div></div><span class="rval" id="r5v">0.00</span></div>
  </div>
</div>

<div class="card">
  <div class="sec">Fuzzificacion</div>
  <div class="grid2" style="margin-bottom:0;gap:16px">
    <div>
      <div class="fsname">Sensor izquierdo — <span id="xiVal">—</span>%</div>
      <div class="frow"><span class="flabel">Blanco</span><div class="ftrack"><div class="ffill fw" id="fiBl"></div></div><span class="fval" id="fvIzqB">0.00</span></div>
      <div class="frow"><span class="flabel">Gris</span><div class="ftrack"><div class="ffill fg" id="fiGr"></div></div><span class="fval" id="fvIzqG">0.00</span></div>
      <div class="frow"><span class="flabel">Negro</span><div class="ftrack"><div class="ffill fn" id="fiNe"></div></div><span class="fval" id="fvIzqN">0.00</span></div>
    </div>
    <div>
      <div class="fsname">Sensor derecho — <span id="xdVal">—</span>%</div>
      <div class="frow"><span class="flabel">Blanco</span><div class="ftrack"><div class="ffill fw" id="fdBl"></div></div><span class="fval" id="fvDerB">0.00</span></div>
      <div class="frow"><span class="flabel">Gris</span><div class="ftrack"><div class="ffill fg" id="fdGr"></div></div><span class="fval" id="fvDerG">0.00</span></div>
      <div class="frow"><span class="flabel">Negro</span><div class="ftrack"><div class="ffill fn" id="fdNe"></div></div><span class="fval" id="fvDerN">0.00</span></div>
    </div>
  </div>
</div>

<div class="card">
  <div class="sec">Log UART</div>
  <div class="logbox" id="logBox"></div>
</div>

<script>
/* === trayectoria reconstruida por PWM ===
   Cada muestra: avanza un paso "hacia adelante" y se desplaza lateralmente
   segun el giro (dif de PWM). Acumula un angulo de rumbo para dibujar curvas. */
const PWM_ESCALA = 20;       // debe coincidir con el #define del ESP/STM32
let traj = [];               // {x, y, estado} en coords del mundo
let heading = -Math.PI/2;    // rumbo actual (apuntando hacia arriba)
let px = 0, py = 0;          // posicion acumulada
const MAX_PTS = 400;

function limpiarPista(){
  traj = []; heading = -Math.PI/2; px = 0; py = 0;
  drawTrack();
}

function pushTraj(d){
  // velocidad de avance = promedio de PWM (mas rapido = pasos mas largos)
  const v = (d.pwm_izq + d.pwm_der) / 2.0;
  const paso = 0.8 + (v / PWM_ESCALA) * 3.0;   // longitud del paso (sobre rango real)

  // cambio de rumbo proporcional al giro (dif PWM).
  // signo NEGATIVO: corrige el sentido (antes el mapa solo iba a la izq).
  // ganancia 0.45: rango de PWM chico (0..20) necesita mas sensibilidad.
  const GANANCIA_GIRO = -0.45;
  heading += d.giro * GANANCIA_GIRO;

  // perdido = ambos negro (R3 alto): marcamos rojo
  let est = 'recto';
  if (d.R3 > 0.5) est = 'perdido';
  else if (Math.abs(d.giro) > 0.15) est = 'giro';

  px += Math.cos(heading) * paso;
  py += Math.sin(heading) * paso;
  traj.push({ x: px, y: py, est });
  if (traj.length > MAX_PTS) traj.shift();
}

function drawTrack(){
  const canvas = document.getElementById('trailCanvas');
  const map = document.getElementById('smap');
  canvas.width = map.offsetWidth; canvas.height = map.offsetHeight;
  const W = canvas.width, H = canvas.height;
  const ctx = canvas.getContext('2d');
  ctx.fillStyle = '#0a0a0a'; ctx.fillRect(0,0,W,H);

  if(traj.length < 2){
    ctx.fillStyle='#444'; ctx.font='12px system-ui'; ctx.textAlign='center';
    ctx.fillText('esperando datos…', W/2, H/2);
    return;
  }

  // calcular bounding box para auto-encuadrar
  let minX=1e9,maxX=-1e9,minY=1e9,maxY=-1e9;
  traj.forEach(p=>{ minX=Math.min(minX,p.x);maxX=Math.max(maxX,p.x);minY=Math.min(minY,p.y);maxY=Math.max(maxY,p.y); });
  const pad=24;
  const spanX=Math.max(maxX-minX,1), spanY=Math.max(maxY-minY,1);
  const sc=Math.min((W-2*pad)/spanX,(H-2*pad)/spanY);
  const ox=(W-spanX*sc)/2-minX*sc, oy=(H-spanY*sc)/2-minY*sc;
  const TX=p=>p.x*sc+ox, TY=p=>p.y*sc+oy;

  // dibujar segmentos coloreados por estado
  ctx.lineWidth=3; ctx.lineCap='round'; ctx.lineJoin='round';
  for(let i=1;i<traj.length;i++){
    const a=traj[i-1], b=traj[i];
    let col='#10b981';                 // recto
    if(b.est==='giro') col='#f59e0b';  // giro
    if(b.est==='perdido') col='#ef4444'; // perdido
    ctx.strokeStyle=col;
    ctx.beginPath(); ctx.moveTo(TX(a),TY(a)); ctx.lineTo(TX(b),TY(b)); ctx.stroke();
  }

  // punto actual
  const u=traj[traj.length-1];
  ctx.fillStyle='#fff';
  ctx.beginPath(); ctx.arc(TX(u),TY(u),5,0,Math.PI*2); ctx.fill();
  ctx.strokeStyle='#6366f1'; ctx.lineWidth=2; ctx.stroke();
}

function pct(v,max){ return (v/max*100).toFixed(1)+'%'; }
function f2(v){ return parseFloat(v).toFixed(2); }
function f1(v){ return parseFloat(v).toFixed(1); }

function updateUI(d){
  document.getElementById('adcIzq').textContent=d.adc_izq;
  document.getElementById('adcDer').textContent=d.adc_der;
  document.getElementById('pwmIzq').textContent=d.pwm_izq;
  document.getElementById('pwmDer').textContent=d.pwm_der;
  document.getElementById('xiVal').textContent=f1(d.xi);
  document.getElementById('xdVal').textContent=f1(d.xd);

  document.getElementById('barIzq').style.width=pct(d.pwm_izq,PWM_ESCALA);
  document.getElementById('barDer').style.width=pct(d.pwm_der,PWM_ESCALA);
  document.getElementById('barIzqN').textContent=d.pwm_izq;
  document.getElementById('barDerN').textContent=d.pwm_der;

  // barra de giro centrada
  const gf=document.getElementById('giroFill');
  const g=d.giro; // -1..1
  if(g>=0){ gf.style.left='50%'; gf.style.width=(g*50)+'%'; }
  else    { gf.style.left=(50+g*50)+'%'; gf.style.width=(-g*50)+'%'; }
  const gt=document.getElementById('giroTxt');
  gt.textContent = Math.abs(g)<0.12 ? 'recto' : (g>0 ? 'gira der' : 'gira izq');

  document.getElementById('r1bar').style.width=(d.R1*100).toFixed(0)+'%';
  document.getElementById('r2bar').style.width=(d.R2*100).toFixed(0)+'%';
  document.getElementById('r3bar').style.width=(d.R3*100).toFixed(0)+'%';
  document.getElementById('r4bar').style.width=(d.R4*100).toFixed(0)+'%';
  document.getElementById('r5bar').style.width=(d.R5*100).toFixed(0)+'%';
  document.getElementById('r1v').textContent=f2(d.R1);
  document.getElementById('r2v').textContent=f2(d.R2);
  document.getElementById('r3v').textContent=f2(d.R3);
  document.getElementById('r4v').textContent=f2(d.R4);
  document.getElementById('r5v').textContent=f2(d.R5);

  document.getElementById('fiBl').style.width=(d.izq_b*100).toFixed(0)+'%';
  document.getElementById('fiGr').style.width=(d.izq_g*100).toFixed(0)+'%';
  document.getElementById('fiNe').style.width=(d.izq_n*100).toFixed(0)+'%';
  document.getElementById('fvIzqB').textContent=f2(d.izq_b);
  document.getElementById('fvIzqG').textContent=f2(d.izq_g);
  document.getElementById('fvIzqN').textContent=f2(d.izq_n);

  document.getElementById('fdBl').style.width=(d.der_b*100).toFixed(0)+'%';
  document.getElementById('fdGr').style.width=(d.der_g*100).toFixed(0)+'%';
  document.getElementById('fdNe').style.width=(d.der_n*100).toFixed(0)+'%';
  document.getElementById('fvDerB').textContent=f2(d.der_b);
  document.getElementById('fvDerG').textContent=f2(d.der_g);
  document.getElementById('fvDerN').textContent=f2(d.der_n);

  if(d.fresco){ pushTraj(d); drawTrack(); }

  const badge=document.getElementById('conn');
  const dot=document.getElementById('liveDot');
  if(d.fresco){
    badge.textContent='en vivo'; badge.className='badge ok';
    dot.className='dot live';
    document.getElementById('statusTxt').textContent='STM32 transmitiendo';
  } else {
    badge.textContent='sin datos'; badge.className='badge stale';
    dot.className='dot dead';
    document.getElementById('statusTxt').textContent='Sin datos recientes';
  }
  document.getElementById('pkts').textContent=d.paquetes+' tramas';
  document.getElementById('latency').textContent=d.fresco?d.ms_ultimo+' ms':'—';

  addLog('IZQ='+d.adc_izq+' DER='+d.adc_der+' PI='+d.pwm_izq+' PD='+d.pwm_der+' giro='+f2(d.giro));
}

function addLog(line){
  const box=document.getElementById('logBox');
  const now=new Date();
  const ts=now.getHours().toString().padStart(2,'0')+':'+now.getMinutes().toString().padStart(2,'0')+':'+now.getSeconds().toString().padStart(2,'0');
  const el=document.createElement('div'); el.className='logline'; el.textContent=ts+'  '+line;
  box.appendChild(el);
  while(box.children.length>25) box.removeChild(box.firstChild);
  box.scrollTop=box.scrollHeight;
}

async function poll(){
  try{ const r=await fetch('/data'); if(r.ok){ const d=await r.json(); updateUI(d); } }
  catch(e){ document.getElementById('conn').textContent='error'; document.getElementById('conn').className='badge stale'; }
  setTimeout(poll,300);
}

drawTrack();
poll();
window.addEventListener('resize', drawTrack);
</script>
</body>
</html>
)=====";

void pagina_principal() {
  String html = String(reinterpret_cast<const __FlashStringHelper*>(HTML_DASH));
  server.send(200, "text/html; charset=utf-8", html);
}

/* ============================================================================
 * SETUP / LOOP
 * ============================================================================ */
void setup() {
  Serial.begin(115200);
  delay(800);
  Serial.println(F("\n== LineFollower ESP8266 v4 =="));
  STM32.begin(UART_BAUD);
  delay(200);
  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS);
  Serial.print(F("IP: ")); Serial.println(WiFi.softAPIP());
  server.on("/",     pagina_principal);
  server.on("/data", endpoint_data);
  server.begin();
  Serial.println(F("Servidor listo"));
}

void loop() {
  server.handleClient();
  while (STM32.available()) {
    char c = STM32.read();
    if (c == '\n') {
      uart_buf.trim();
      if (uart_buf.length() > 5) {
        bool ok = parsearLinea(uart_buf);
        Serial.print(ok ? F("[OK] ") : F("[??] "));
        Serial.println(uart_buf);
      }
      uart_buf = "";
    } else if (c >= 32 && c <= 126) {
      uart_buf += c;
      if (uart_buf.length() > 80) uart_buf = "";
    }
  }
  yield();
}
