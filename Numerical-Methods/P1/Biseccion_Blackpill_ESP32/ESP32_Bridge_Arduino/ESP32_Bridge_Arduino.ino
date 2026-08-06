/*
 * ESP8266 (NodeMCU V3) Web Server para Métodos Numéricos
 * PARTE 1: Bisección (RLC Transitorio)
 * PARTE 2: Gauss-Jordan (Sistema 6x6 Mallas)
 * 
 * Interfaz web gráfica para controlar STM32 Blackpill
 * 
 * Conexiones NodeMCU V3:
 * D6 (GPIO12) TX → STM32 PA10 (RX1)
 * D5 (GPIO14) RX ← STM32 PA9 (TX1)
 * GND común
 * 
 * NOTA IMPORTANTE: D8 (GPIO15) NO debe usarse como RX porque es un pin
 * de boot del ESP8266 y causa problemas al reiniciar conectado al STM32
 * 
 * Características:
 * - Interfaz web con dos modos (Bisección / Gauss-Jordan)
 * - Gráfica en tiempo real de iteraciones de bisección
 * - Formulario matriz 6x6 para Gauss-Jordan
 * - WebSocket para comunicación en tiempo real
 * - Historial de cálculos
 * - Compatible con Access Point (WiFi propio del ESP8266)
 */

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <WebSocketsServer.h>
#include <SoftwareSerial.h>

// ===== CONFIGURACIÓN WiFi =====
// Modo 1: Access Point (el ESP8266 crea su propio WiFi)
const char* ap_ssid = "RLC_Calculator";
const char* ap_password = "rlc12345";  // Mínimo 8 caracteres

// Modo 2: Conectar a WiFi existente (comentar líneas AP y descomentar estas)
// const char* wifi_ssid = "TU_WIFI";
// const char* wifi_password = "TU_PASSWORD";

// ===== CONFIGURACIÓN UART al STM32 =====
#define STM32_RX 14  // D5 (GPIO14) ← STM32 TX (PA9)
#define STM32_TX 12  // D6 (GPIO12) → STM32 RX (PA10)
#define BAUD_RATE 9600

SoftwareSerial STM32Serial(STM32_RX, STM32_TX);  // (RX, TX)

// ===== SERVIDOR WEB Y WEBSOCKET =====
ESP8266WebServer server(80);
WebSocketsServer webSocket(81);

// ===== VARIABLES GLOBALES =====
String uartBuffer = "";
int modoActual = 1;  // 1=Bisección, 2=Gauss-Jordan

// Datos de Bisección
struct CalculationData {
    double L;
    double C;
    double qq0;
    double t;
    double a;
    double b;
    int cifras;
    double resultado;
    int iteraciones;
    bool enProceso;
} currentCalc;

// Datos de Gauss-Jordan
struct GaussJordanData {
    double matriz[6][7];  // Matriz aumentada 6x7
    double corrientes[6]; // Resultados I1...I6
    bool enProceso;
} gaussData;

// Historial de cálculos
struct HistoryEntry {
    double L, C, R;
    int iter;
    String timestamp;
};
HistoryEntry history[5];
int historyCount = 0;

// Acumulador de resultados Gauss-Jordan
double gaussResults[6] = {0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
int gaussResultCount = 0;

// ===== HTML DE LA INTERFAZ WEB =====
const char HTML_PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang='es'>
<head>
    <meta charset='UTF-8'>
    <meta name='viewport' content='width=device-width, initial-scale=1.0'>
    <title>Métodos Numéricos - STM32</title>
    <script src='https://cdn.jsdelivr.net/npm/chart.js'></script>
    <style>
        * { margin: 0; padding: 0; box-sizing: border-box; }
        body {
            font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            min-height: 100vh;
            padding: 20px;
        }
        .container {
            max-width: 1200px;
            margin: 0 auto;
            background: white;
            border-radius: 20px;
            box-shadow: 0 20px 60px rgba(0,0,0,0.3);
            overflow: hidden;
        }
        .header {
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            color: white;
            padding: 30px;
            text-align: center;
        }
        .header h1 { font-size: 2em; margin-bottom: 10px; }
        .header p { opacity: 0.9; font-size: 1.1em; }
        .content {
            display: grid;
            grid-template-columns: 1fr 1fr;
            gap: 30px;
            padding: 30px;
        }
        .card {
            background: #f8f9fa;
            border-radius: 15px;
            padding: 25px;
            box-shadow: 0 4px 6px rgba(0,0,0,0.1);
        }
        .card h2 {
            color: #667eea;
            margin-bottom: 20px;
            font-size: 1.5em;
            border-bottom: 2px solid #667eea;
            padding-bottom: 10px;
        }
        .form-group {
            margin-bottom: 20px;
        }
        .form-group label {
            display: block;
            margin-bottom: 8px;
            color: #333;
            font-weight: 600;
        }
        .form-group input {
            width: 100%;
            padding: 12px;
            border: 2px solid #ddd;
            border-radius: 8px;
            font-size: 1em;
            transition: border-color 0.3s;
        }
        .form-group input:focus {
            outline: none;
            border-color: #667eea;
        }
        .form-row {
            display: grid;
            grid-template-columns: 1fr 1fr;
            gap: 15px;
        }
        .btn {
            width: 100%;
            padding: 15px;
            font-size: 1.1em;
            font-weight: bold;
            border: none;
            border-radius: 10px;
            cursor: pointer;
            transition: all 0.3s;
            margin-top: 10px;
        }
        .btn-primary {
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            color: white;
        }
        .btn-primary:hover {
            transform: translateY(-2px);
            box-shadow: 0 10px 20px rgba(102, 126, 234, 0.4);
        }
        .btn-primary:disabled {
            background: #ccc;
            cursor: not-allowed;
            transform: none;
        }
        .status {
            padding: 15px;
            border-radius: 10px;
            margin-bottom: 20px;
            font-weight: 600;
            text-align: center;
        }
        .status-idle { background: #e7f3ff; color: #0066cc; }
        .status-calculating { background: #fff3cd; color: #856404; }
        .status-complete { background: #d4edda; color: #155724; }
        .status-error { background: #f8d7da; color: #721c24; }
        .result-box {
            background: white;
            border-left: 4px solid #667eea;
            padding: 20px;
            margin-bottom: 15px;
            border-radius: 8px;
        }
        .result-box h3 { color: #667eea; margin-bottom: 10px; }
        .result-value {
            font-size: 2em;
            font-weight: bold;
            color: #333;
            margin: 10px 0;
        }
        .iteration-list {
            max-height: 300px;
            overflow-y: auto;
            background: white;
            border-radius: 8px;
            padding: 15px;
        }
        .iteration-item {
            padding: 10px;
            border-bottom: 1px solid #eee;
            font-family: 'Courier New', monospace;
            font-size: 0.9em;
        }
        .chart-container {
            position: relative;
            height: 300px;
            margin-top: 20px;
        }
        .history-item {
            background: white;
            padding: 15px;
            border-radius: 8px;
            margin-bottom: 10px;
            border-left: 4px solid #764ba2;
        }
        .connection-status {
            position: fixed;
            top: 20px;
            right: 20px;
            padding: 10px 20px;
            border-radius: 20px;
            font-weight: bold;
            z-index: 1000;
        }
        .connected { background: #28a745; color: white; }
        .disconnected { background: #dc3545; color: white; }
        @media (max-width: 768px) {
            .content { grid-template-columns: 1fr; }
            .form-row { grid-template-columns: 1fr; }
        }
        .validation-panel {
            background: #f0f4ff;
            border: 1px solid #c5cae9;
            border-radius: 8px;
            padding: 12px 15px;
            margin-top: 12px;
            font-size: 0.85em;
            line-height: 2.0;
        }
        .tab-nav { display: flex; background: #f0f0f0; border-bottom: 2px solid #667eea; }
        .tab-btn {
            flex: 1; padding: 14px; border: none; background: transparent;
            font-size: 1em; font-weight: 600; cursor: pointer; color: #555;
            transition: all 0.2s;
        }
        .tab-btn.active { background: white; color: #667eea; border-bottom: 3px solid #667eea; margin-bottom: -2px; }
        .tab-btn:hover:not(.active) { background: #e0e0e0; }
        .tab-content { display: none; }
        .tab-content.active { display: block; }
        .matrix-preview {
            background: #1e1e2e; color: #cdd6f4;
            border-radius: 8px; padding: 12px 16px;
            font-family: 'Courier New', monospace; font-size: 0.78em;
            margin: 10px 0; line-height: 1.8; overflow-x: auto;
        }
        .matrix-preview .fixed { color: #a6e3a1; }
        .matrix-preview .var   { color: #f9e2af; }
        .curr-table { width: 100%; border-collapse: collapse; margin-top: 10px; }
        .curr-table th { background: #667eea; color: white; padding: 8px; text-align: center; }
        .curr-table td { padding: 8px; border: 1px solid #ddd; text-align: center; }
        .curr-table tr:nth-child(even) td { background: #f8f9fa; }
        .curr-value { font-size: 1.2em; font-weight: bold; color: #667eea; }
        .btn-reset {
            flex: none; padding: 14px 18px; border: none; border-left: 1px solid #ddd;
            background: #fff3cd; font-size: 0.9em; font-weight: 600; cursor: pointer;
            color: #856404; transition: all 0.2s;
        }
        .btn-reset:hover { background: #ffe69c; }
    </style>
</head>
<body>
    <div class='connection-status' id='wsStatus'>Desconectado</div>
    
    <div class='container'>
        <div class='header'>
            <h1>⚡ Métodos Numéricos</h1>
            <p>Bisección RLC + Gauss-Jordan Mallas — STM32 Blackpill</p>
        </div>

        <div class='tab-nav'>
            <button class='tab-btn active' id='btnBisec' onclick='switchTab("biseccion")'>📡 Bisección RLC</button>
            <button class='tab-btn' id='btnMallas' onclick='switchTab("mallas")'>🔌 Análisis de Mallas</button>
            <button class='btn-reset' onclick='resetSTM32()' title='Fuerza MODO 1 en el STM32 y desbloquea los botones'>🔄 Reset STM32</button>
        </div>

        <div id='tab-biseccion' class='tab-content active'>
        <div class='content'>
            <!-- Columna Izquierda: Formulario -->
            <div>
                <div class='card'>
                    <h2>📊 Parámetros del Circuito</h2>
                    <form id='calcForm'>
                        <div class='form-group'>
                            <label>Inductancia L (Henry)</label>
                            <input type='number' id='L' step='any' value='0.001' required>
                        </div>
                        <div class='form-group'>
                            <label>Capacitancia C (Farad)</label>
                            <input type='number' id='C' step='any' value='0.000001' required>
                        </div>
                        <div class='form-row'>
                            <div class='form-group'>
                                <label>Intervalo a (Ω)</label>
                                <input type='number' id='a' step='any' value='0' required>
                            </div>
                            <div class='form-group'>
                                <label>Intervalo b (Ω)</label>
                                <input type='number' id='b' step='any' value='100' required>
                            </div>
                        </div>
                        <div class='form-group'>
                            <label>Cifras significativas (n) &nbsp;<small style='color:#888;font-weight:normal;'>εs = 0.5×10^(2-n) %</small></label>
                            <input type='number' id='cifras' min='1' max='8' value='4' required>
                        </div>
                        <div class='form-row'>
                            <div class='form-group'>
                                <label>Carga inicial q₀ (C)</label>
                                <input type='number' id='qq0' step='any' value='0.5' required>
                            </div>
                            <div class='form-group'>
                                <label>Tiempo t (s)</label>
                                <input type='number' id='t' step='any' value='0.00002' required>
                            </div>
                        </div>
                        <div id='validPanel' class='validation-panel' style='display:none;'>
                            <strong>📐 Verificación del intervalo</strong>
                            <div id='validContent' style='margin-top:4px;'></div>
                        </div>
                        <button type='button' class='btn btn-primary' id='calcBtn' onclick='calcular()'>
                            🚀 CALCULAR RESISTENCIA
                        </button>
                    </form>
                </div>
                
                <div class='card' style='margin-top: 20px;'>
                    <h2>📜 Historial</h2>
                    <div id='history'></div>
                </div>
            </div>
            
            <!-- Columna Derecha: Resultados -->
            <div>
                <div class='card'>
                    <div id='statusBox' class='status status-idle'>
                        ⏳ Esperando cálculo...
                    </div>
                    
                    <div id='results' style='display:none;'>
                        <div class='result-box'>
                            <h3>✅ Resistencia Crítica</h3>
                            <div class='result-value' id='resultR'>-- Ω</div>
                            <p>Iteraciones: <strong id='resultIter'>--</strong> &nbsp;|&nbsp; n = <strong id='resultCifras'>--</strong></p>
                            <p>R teórica = 2√(L/C) = <strong id='resultTheory'>--</strong> Ω</p>
                            <p style='font-size:0.85em;color:#888;margin-top:6px;'>Calculado con: L=<strong id='resultL'>--</strong> H &nbsp; C=<strong id='resultC'>--</strong> F</p>
                        </div>
                        
                        <h2>📈 Convergencia</h2>
                        <div class='chart-container'>
                            <canvas id='chartCanvas'></canvas>
                        </div>
                    </div>
                </div>
                
                <div class='card' style='margin-top: 20px;'>
                    <h2>🔄 Iteraciones en Vivo</h2>
                    <div class='iteration-list' id='iterations'></div>
                </div>
            </div>
        </div>
        </div><!-- end tab-biseccion -->

        <div id='tab-mallas' class='tab-content'>
        <div class='content'>
            <!-- Columna Izquierda: Formulario Mallas -->
            <div>
                <div class='card'>
                    <h2>🔌 Parámetros de Resistencias</h2>
                    <div class='matrix-preview'><span class='var'>Row 0 (KVL):</span> [<span class='var'>R1</span>  0   <span class='var'>R6</span>  0   0   <span class='var'>R5</span>] [I12] = [<span class='var'>VCC</span>]
<span class='var'>Row 1 (KVL):</span> [0   <span class='var'>R2</span>  <span class='var'>R6</span>  <span class='var'>R3</span>  <span class='var'>R4</span>  0  ] [I23] = [0]
<span class='fixed'>Row 2 (KCL):</span> [1  -1  -1   0   0   0  ] [I25] = [0]
<span class='fixed'>Row 3 (KCL):</span> [0   1   0  -1   0   0  ] [I34] = [0]
<span class='fixed'>Row 4 (KCL):</span> [0   0   0   1  -1   0  ] [I45] = [0]
<span class='fixed'>Row 5 (KCL):</span> [0   0   1   0   1  -1  ] [I56] = [0]</div>
                    <p style='font-size:0.8em;color:#888;margin-bottom:12px;'>
                        Filas <span style='color:#a6e3a1;font-weight:bold;'>verdes (KCL)</span>: coeficientes fijos.
                        Ingresa solo los valores <span style='color:#f9e2af;font-weight:bold;'>amarillos</span>.
                    </p>
                    <div class='form-row'>
                        <div class='form-group'>
                            <label>R1 (Ω)</label>
                            <input type='number' id='gR1' step='any' value='10' min='0.001'>
                        </div>
                        <div class='form-group'>
                            <label>R2 (Ω)</label>
                            <input type='number' id='gR2' step='any' value='20' min='0.001'>
                        </div>
                    </div>
                    <div class='form-row'>
                        <div class='form-group'>
                            <label>R3 (Ω)</label>
                            <input type='number' id='gR3' step='any' value='15' min='0.001'>
                        </div>
                        <div class='form-group'>
                            <label>R4 (Ω)</label>
                            <input type='number' id='gR4' step='any' value='30' min='0.001'>
                        </div>
                    </div>
                    <div class='form-row'>
                        <div class='form-group'>
                            <label>R5 (Ω)</label>
                            <input type='number' id='gR5' step='any' value='25' min='0.001'>
                        </div>
                        <div class='form-group'>
                            <label>R6 (Ω) — compartida</label>
                            <input type='number' id='gR6' step='any' value='5' min='0.001'>
                        </div>
                    </div>
                    <div class='form-row'>
                        <div class='form-group'>
                            <label>VCC (V)</label>
                            <input type='number' id='gVCC' step='any' value='12'>
                        </div>
                    </div>
                    <button class='btn btn-primary' id='gaussBtn' onclick='resolverMallas()'>
                        🔢 RESOLVER MALLAS
                    </button>
                </div>
            </div>
            <!-- Columna Derecha: Resultados Mallas -->
            <div>
                <div class='card'>
                    <div id='gaussStatus' class='status status-idle'>⏳ Esperando resolución...</div>
                    <div id='gaussResults' style='display:none;'>
                        <div class='result-box'>
                            <h3>✅ Corrientes de Malla</h3>
                            <table class='curr-table'>
                                <tr><th>Corriente</th><th>Valor</th><th>Rama</th></tr>
                                <tr><td><b>I<sub>12</sub></b></td><td><span class='curr-value' id='gI1'>--</span></td><td>Malla 1→2</td></tr>
                                <tr><td><b>I<sub>23</sub></b></td><td><span class='curr-value' id='gI2'>--</span></td><td>Malla 2→3</td></tr>
                                <tr><td><b>I<sub>25</sub></b></td><td><span class='curr-value' id='gI3'>--</span></td><td>Malla 2→5</td></tr>
                                <tr><td><b>I<sub>34</sub></b></td><td><span class='curr-value' id='gI4'>--</span></td><td>Malla 3→4</td></tr>
                                <tr><td><b>I<sub>45</sub></b></td><td><span class='curr-value' id='gI5'>--</span></td><td>Malla 4→5</td></tr>
                                <tr><td><b>I<sub>56</sub></b></td><td><span class='curr-value' id='gI6'>--</span></td><td>Malla 5→6</td></tr>
                            </table>
                        </div>
                    </div>
                </div>
                <div class='card' style='margin-top:20px;'>
                    <h2>📋 Log STM32</h2>
                    <div class='iteration-list' id='gaussLog' style='font-family:monospace;font-size:0.85em;'></div>
                </div>
            </div>
        </div>
        </div><!-- end tab-mallas -->
    </div><!-- end container -->

    <script>
        let ws;
        let chart;
        let iterationData = [];
        
        // ===== VALIDACIÓN DEL INTERVALO EN EL NAVEGADOR =====
        // t y qq0 son fijos (igual que en el STM32)
        const T_FIXED   = 0.00002;
        const QQ0_FIXED = 0.5;

        // Replica la función f(R) del STM32.
        // Keil MicroLib: sqrt(negativo) devuelve 0, así que en la zona
        // sobreamortiguada (R > R_crit) cos(0·t)=1 y la fórmula degenera
        // en e^(-α·t) - qq0, cuya raíz es R = (2L/t)·ln(1/qq0).
        function evaluarF(R, L, C, qq0, t) {
            const alpha   = R / (2.0 * L);
            const disc    = 1.0 / (L * C) - alpha * alpha;
            const omegad  = disc > 0 ? Math.sqrt(disc) : 0.0;
            return Math.exp(-alpha * t) * Math.cos(omegad * t) - qq0;
        }

        function actualizarValidacion() {
            const L   = parseFloat(document.getElementById('L').value);
            const C   = parseFloat(document.getElementById('C').value);
            const a   = parseFloat(document.getElementById('a').value);
            const b   = parseFloat(document.getElementById('b').value);
            const qq0 = parseFloat(document.getElementById('qq0').value);
            const t   = parseFloat(document.getElementById('t').value);
            const panel = document.getElementById('validPanel');
            if(isNaN(L)||isNaN(C)||isNaN(a)||isNaN(b)||isNaN(qq0)||isNaN(t)||L<=0||C<=0||t<=0) {
                panel.style.display = 'none'; return;
            }
            const Rcrit = 2.0 * Math.sqrt(L / C);
            // Raíz aproximada en la zona sobreamortiguada (lo que calcula el STM32)
            const Rroot = (2.0 * L / t) * Math.log(1.0 / qq0);
            const fa = evaluarF(a, L, C, qq0, t);
            const fb = evaluarF(b, L, C, qq0, t);
            const valido = fa * fb < 0;

            let html = `R<sub>cr</sub>=2√(L/C)=<b>${Rcrit.toFixed(2)} Ω</b> &nbsp;|&nbsp; R̂ actual≈<b>${Rroot.toFixed(2)} Ω</b> <span style='color:#888;font-size:0.85em;'>(valores del form)</span><br>`;
            const cA = fa >= 0 ? '#2d6a4f' : '#c0392b';
            const cB = fb <= 0 ? '#2d6a4f' : '#c0392b';
            html += `<span style='color:${cA}'>f(${a}) = ${fa.toFixed(4)} ${fa>=0?'(+)':'(-)'}</span>&nbsp;&nbsp;`;
            html += `<span style='color:${cB}'>f(${b}) = ${fb.toFixed(4)} ${fb<=0?'(-)':'(+)'}</span><br>`;
            if(valido) {
                html += `<b style='color:#155724'>✅ Intervalo válido — hay cambio de signo</b>`;
            } else {
                html += `<b style='color:#721c24'>❌ NO válido — mismo signo, bisección fallará</b><br>`;
                const bSug = Math.ceil(Rroot * 1.5 / 10) * 10;
                html += `💡 Sugerencia: <button onclick="document.getElementById('b').value=${bSug};actualizarValidacion();" style="padding:2px 10px;border-radius:4px;border:1px solid #667eea;background:#eef;cursor:pointer">usar b = ${bSug} Ω</button>`;
            }
            document.getElementById('validContent').innerHTML = html;
            panel.style.display = 'block';
        }

        // Conectar WebSocket
        function connectWebSocket() {
            console.log(">>> Intentando conectar WebSocket...");
            ws = new WebSocket('ws://' + location.hostname + ':81');
            
            ws.onopen = function() {
                console.log(">>> ✓ WebSocket conectado!");
                document.getElementById('wsStatus').textContent = 'Conectado';
                document.getElementById('wsStatus').className = 'connection-status connected';
            };
            
            ws.onclose = function() {
                console.log(">>> ✗ WebSocket desconectado");
                document.getElementById('wsStatus').textContent = 'Desconectado';
                document.getElementById('wsStatus').className = 'connection-status disconnected';
                setTimeout(connectWebSocket, 3000);
            };
            
            ws.onerror = function(error) {
                console.error(">>> ✗ WebSocket error:", error);
            };
            
            ws.onmessage = function(event) {
                console.log(">>> Mensaje recibido:", event.data);
                const data = JSON.parse(event.data);
                handleMessage(data);
            };
        }
        
        // Manejar mensajes del WebSocket
        function handleMessage(data) {
            if(data.type === 'iteration') {
                addIteration(data);
                updateChart(data);
            } else if(data.type === 'result') {
                showResult(data);
            } else if(data.type === 'error') {
                updateStatus('❌ ' + data.message, 'error');
                document.getElementById('calcBtn').disabled = false;
                const gb = document.getElementById('gaussBtn');
                if(gb) gb.disabled = false;
                updateGaussStatus('❌ ' + data.message, 'error');
            } else if(data.type === 'status') {
                updateStatus(data.message, data.statusType);
            } else if(data.type === 'gauss_result') {
                showGaussResult(data);
            } else if(data.type === 'gauss_log') {
                addGaussLog(data.line);
            }
        }
        
        // Agregar iteración a la lista
        function addIteration(data) {
            const div = document.createElement('div');
            div.className = 'iteration-item';
            div.textContent = `Iter ${data.iter}: R=${data.R.toFixed(6)} Ω, f(R)=${data.fR.toFixed(6)}, Error=${data.error.toFixed(6)}`;
            const container = document.getElementById('iterations');
            container.insertBefore(div, container.firstChild);
            if(container.children.length > 20) container.removeChild(container.lastChild);
        }
        
        // Actualizar gráfica
        function updateChart(data) {
            iterationData.push({x: data.iter, y: data.R});
            try { if(chart) chart.update(); } catch(e) {}
        }
        
        // Mostrar resultado final
        function showResult(data) {
            document.getElementById('results').style.display = 'block';
            document.getElementById('resultR').textContent = data.R.toFixed(6) + ' Ω';
            document.getElementById('resultIter').textContent = data.iterations;
            document.getElementById('resultTheory').textContent = data.theory.toFixed(6);
            document.getElementById('resultL').textContent = data.L.toExponential(4);
            document.getElementById('resultC').textContent = data.C.toExponential(4);
            document.getElementById('resultCifras').textContent = data.cifras || '?';
            updateStatus('✅ Cálculo completado', 'complete');
            
            // Agregar al historial
            addToHistory(data);
            
            // Habilitar botón
            document.getElementById('calcBtn').disabled = false;
        }
        
        // Actualizar estado
        function updateStatus(message, type) {
            const box = document.getElementById('statusBox');
            box.textContent = message;
            box.className = 'status status-' + type;
        }
        
        // Agregar al historial
        function addToHistory(data) {
            const div = document.createElement('div');
            div.className = 'history-item';
            div.innerHTML = `
                <strong>R = ${data.R.toFixed(4)} Ω</strong><br>
                L=${data.L} H, C=${data.C} F<br>
                ${data.iterations} iteraciones
            `;
            const container = document.getElementById('history');
            container.insertBefore(div, container.firstChild);
            if(container.children.length > 5) container.removeChild(container.lastChild);
        }
        
        // Inicializar gráfica
        function initChart() {
            if(typeof Chart === 'undefined') {
                console.warn("Chart.js no disponible (sin acceso a internet)");
                return;
            }
            const ctx = document.getElementById('chartCanvas').getContext('2d');
            chart = new Chart(ctx, {
                type: 'line',
                data: {
                    datasets: [{
                        label: 'Resistencia R (Ω)',
                        data: iterationData,
                        borderColor: '#667eea',
                        backgroundColor: 'rgba(102, 126, 234, 0.1)',
                        tension: 0.4,
                        fill: true
                    }]
                },
                options: {
                    responsive: true,
                    maintainAspectRatio: false,
                    scales: {
                        x: { title: { display: true, text: 'Iteración' } },
                        y: { title: { display: true, text: 'R (Ω)' } }
                    },
                    plugins: {
                        legend: { display: true },
                        tooltip: { mode: 'index', intersect: false }
                    }
                }
            });
        }
        
        // Función para calcular (llamada desde onclick)
        function calcular() {
            console.log(">>> BOTÓN CALCULAR PRESIONADO");
            
            // Verificar conexión WebSocket
            if(!ws || ws.readyState !== WebSocket.OPEN) {
                console.error("WebSocket no está conectado!");
                updateStatus('❌ Error: WebSocket desconectado', 'error');
                return;
            }
            
            console.log(">>> WebSocket listo, preparando datos...");
            
            const cifrasVal = parseInt(document.getElementById('cifras').value) || 4;
            const qq0Val = parseFloat(document.getElementById('qq0').value);
            const tVal   = parseFloat(document.getElementById('t').value);
            const data = {
                cmd: "BISECCION",
                L: parseFloat(document.getElementById('L').value),
                C: parseFloat(document.getElementById('C').value),
                qq0: qq0Val,
                t: tVal,
                a: parseFloat(document.getElementById('a').value),
                b: parseFloat(document.getElementById('b').value),
                cifras: cifrasVal
            };
            
            console.log(">>> Datos preparados:", data);
            
            // Validar intervalo ANTES de enviar al STM32
            actualizarValidacion();
            const _fa = evaluarF(data.a, data.L, data.C, qq0Val, tVal);
            const _fb = evaluarF(data.b, data.L, data.C, qq0Val, tVal);
            if(_fa * _fb >= 0) {
                updateStatus('❌ Intervalo ['+data.a+', '+data.b+'] no válido. Revisa el panel de verificación.', 'error');
                return;
            }

            // Limpiar datos anteriores
            iterationData = [];
            document.getElementById('iterations').innerHTML = '';
            if(chart) { try { chart.destroy(); } catch(e) {} chart = null; }
            
            // Enviar al WebSocket PRIMERO (antes de initChart para evitar errores de CDN)
            const jsonStr = JSON.stringify(data);
            console.log(">>> Enviando JSON:", jsonStr);
            
            try {
                ws.send(jsonStr);
                console.log(">>> ✓ Mensaje enviado correctamente");
                updateStatus('⚙️ Enviando comandos al STM32...', 'calculating');
                document.getElementById('calcBtn').disabled = true;
            } catch(err) {
                console.error(">>> ✗ Error al enviar:", err);
                updateStatus('❌ Error al enviar: ' + err.message, 'error');
                return;
            }
            
            // Intentar inicializar gráfica (puede fallar si Chart.js no cargó por falta de internet)
            try { initChart(); } catch(e) { console.warn("Chart.js no disponible:", e); }
        }
        
        // === FUNCIONES GAUSS-JORDAN ===
        function switchTab(tab) {
            document.getElementById('tab-biseccion').classList.toggle('active', tab === 'biseccion');
            document.getElementById('tab-mallas').classList.toggle('active', tab === 'mallas');
            document.getElementById('btnBisec').classList.toggle('active', tab === 'biseccion');
            document.getElementById('btnMallas').classList.toggle('active', tab === 'mallas');
        }

        // Fuerza MODO 1 en STM32: rompe cualquier ciclo LCD, resetea modo,
        // y re-habilita ambos botones en caso de que se hayan quedado bloqueados.
        function resetSTM32() {
            if(!ws || ws.readyState !== WebSocket.OPEN) {
                alert('WebSocket desconectado'); return;
            }
            ws.send(JSON.stringify({cmd: 'RESET_STM32'}));
            document.getElementById('calcBtn').disabled = false;
            const gb = document.getElementById('gaussBtn');
            if(gb) gb.disabled = false;
            updateStatus('🔄 STM32 reseteado a Modo 1', 'idle');
            updateGaussStatus('🔄 STM32 reseteado a Modo 1', 'idle');
        }

        function resolverMallas() {
            if(!ws || ws.readyState !== WebSocket.OPEN) {
                updateGaussStatus('❌ WebSocket desconectado', 'error'); return;
            }
            const R1  = parseFloat(document.getElementById('gR1').value);
            const R2  = parseFloat(document.getElementById('gR2').value);
            const R3  = parseFloat(document.getElementById('gR3').value);
            const R4  = parseFloat(document.getElementById('gR4').value);
            const R5  = parseFloat(document.getElementById('gR5').value);
            const R6  = parseFloat(document.getElementById('gR6').value);
            const VCC = parseFloat(document.getElementById('gVCC').value);
            if([R1,R2,R3,R4,R5,R6].some(v => isNaN(v) || v <= 0) || isNaN(VCC)) {
                updateGaussStatus('❌ Todos los valores de resistencia deben ser > 0', 'error'); return;
            }
            const data = { cmd: 'GAUSS_JORDAN', R1, R2, R3, R4, R5, R6, VCC };
            try {
                ws.send(JSON.stringify(data));
                document.getElementById('gaussBtn').disabled = true;
                document.getElementById('gaussResults').style.display = 'none';
                document.getElementById('gaussLog').innerHTML = '';
                updateGaussStatus('⚙️ Enviando matriz al STM32...', 'calculating');
            } catch(e) {
                updateGaussStatus('❌ Error: ' + e.message, 'error');
            }
        }

        function updateGaussStatus(msg, type) {
            const box = document.getElementById('gaussStatus');
            if(!box) return;
            box.textContent = msg;
            box.className = 'status status-' + type;
        }

        function showGaussResult(data) {
            document.getElementById('gaussResults').style.display = 'block';
            ['I1','I2','I3','I4','I5','I6'].forEach(function(k) {
                const el = document.getElementById('g' + k);
                if(el) el.textContent = ((data[k] || 0).toFixed(6)) + ' A';
            });
            updateGaussStatus('✅ Solución encontrada', 'complete');
            const gb = document.getElementById('gaussBtn');
            if(gb) gb.disabled = false;
        }

        function addGaussLog(line) {
            const div = document.createElement('div');
            div.className = 'iteration-item';
            div.textContent = line;
            const c = document.getElementById('gaussLog');
            if(!c) return;
            c.appendChild(div);
            c.scrollTop = c.scrollHeight;
            if(c.children.length > 60) c.removeChild(c.firstChild);
        }

        // Inicializar
        console.log(">>> Inicializando aplicación...");
        connectWebSocket();
        initChart();

        // Validación en tiempo real al cambiar L, C, a, b, qq0 o t
        ['L', 'C', 'a', 'b', 'qq0', 't'].forEach(function(id) {
            document.getElementById(id).addEventListener('input', actualizarValidacion);
        });
        actualizarValidacion();  // Mostrar estado inicial

        console.log(">>> ✓ Aplicación lista");
    </script>
</body>
</html>
)rawliteral";

// ===== FUNCIONES DEL SERVIDOR WEB =====
void handleRoot() {
    server.send_P(200, "text/html", HTML_PAGE);
}

void handleNotFound() {
    server.send(404, "text/plain", "404: Not found");
}

// ===== EVENTOS WEBSOCKET =====
void webSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length) {
    if(type == WStype_CONNECTED) {
        Serial.printf(">>> WebSocket Cliente #%u conectado!\n", num);
    }
    else if(type == WStype_DISCONNECTED) {
        Serial.printf(">>> WebSocket Cliente #%u desconectado\n", num);
    }
    else if(type == WStype_TEXT) {
        String message = String((char*)payload);
        
        Serial.println("\n=== MENSAJE RECIBIDO DEL NAVEGADOR ===");
        Serial.println(message);
        Serial.println("=======================================\n");
        
        // Detectar tipo de comando
        if(message.indexOf("\"cmd\":\"MODO\"") > 0) {
            Serial.println(">>> Procesando comando: MODO");
            handleModoCommand(message);
        }
        else if(message.indexOf("\"cmd\":\"BISECCION\"") > 0) {
            Serial.println(">>> Procesando comando: BISECCION");
            sendBiseccionCommands(message);
        }
        else if(message.indexOf("\"cmd\":\"GAUSS_JORDAN\"") > 0) {
            Serial.println(">>> Procesando comando: GAUSS_JORDAN");
            sendGaussJordanCommands(message);
        }
        else if(message.indexOf("\"cmd\":\"RESET_STM32\"") > 0) {
            Serial.println(">>> Procesando comando: RESET_STM32");
            sendModo1();
        }
        else {
            Serial.println(">>> COMANDO NO RECONOCIDO");
        }
    }
}

// ===== ENVIAR COMANDOS AL STM32 =====
// ===== ENVIAR COMANDOS AL STM32 =====

// Comando de cambio de modo
void handleModoCommand(String jsonData) {
    int modo = (int)extractValue(jsonData, "\"valor\":");
    STM32Serial.print("MODO ");
    STM32Serial.println(modo);
    modoActual = modo;
    Serial.print("Modo cambiado a: ");
    Serial.println(modo);
}

// Fuerza MODO 1 en el STM32: rompe cualquier ciclo LCD y regresa al main loop.
// NOTA: MODO 1 solo imprime ">>> MODO 1: BISECCION..." (~35 chars, <50ms).
// NO imprime el menú completo (eso solo lo hace el comando MENU).
void sendModo1() {
    sendSlowln("MODO 1");
    delay(300);  // Dar tiempo al STM32 de procesar y volver al main loop
    modoActual = 1;
    Serial.println("MODO 1 enviado al STM32");
}

// Comandos para Bisección
void sendBiseccionCommands(String jsonData) {
    double L = extractValue(jsonData, "\"L\":");
    double C = extractValue(jsonData, "\"C\":");
    double qq0 = extractValue(jsonData, "\"qq0\":");
    double t = extractValue(jsonData, "\"t\":");
    double a = extractValue(jsonData, "\"a\":");
    double b = extractValue(jsonData, "\"b\":");
    int cifras = (int)extractValue(jsonData, "\"cifras\":");
    
    currentCalc.L = L;
    currentCalc.C = C;
    currentCalc.cifras = cifras;
    currentCalc.enProceso = true;

    char cmd[50];

    // Enviar MODO 1 primero: garantiza modo correcto sin importar el estado previo.
    // MODO 1 solo responde ">>> MODO 1: BISECCION..." (~35 chars) — NO imprime el menú.
    // Esto también rompe el ciclo LCD si el STM32 estaba mostrando resultados Gauss-Jordan.
    sendModo1();  // incluye delay(300) interno

    sprintf(cmd, "L %f", L);
    sendSlowln(cmd);
    delay(200);
    
    sprintf(cmd, "C %e", C);
    sendSlowln(cmd);
    delay(200);
    
    sprintf(cmd, "QQ0 %f", qq0);
    sendSlowln(cmd);
    delay(200);
    
    sprintf(cmd, "T %f", t);
    sendSlowln(cmd);
    delay(200);
    
    sprintf(cmd, "INTERVALO %.0f %.0f", a, b);
    sendSlowln(cmd);
    delay(200);
    
    sprintf(cmd, "CIFRAS %d", cifras);
    sendSlowln(cmd);
    delay(200);
    
    sendSlowln("EJECUTAR");
    
    Serial.println("Comandos Biseccion enviados al STM32");
}

// Comandos para Gauss-Jordan
// JSON: {"cmd":"GAUSS_JORDAN","R1":v,"R2":v,"R3":v,"R5":v,"R6":v,"VCC":v}
// Matriz de mallas (6x7 aumentada):
//  Row0 [R1, 0,  R6,  0,  0,  R5 | VCC]  KVL malla 1
//  Row1 [0,  R2, R6,  R3, R1, 0  | 0  ]  KVL malla 2
//  Row2 [1, -1, -1,   0,  0,  0  | 0  ]  KCL nodo 1
//  Row3 [0,  1,  0,  -1,  0,  0  | 0  ]  KCL nodo 2
//  Row4 [0,  0,  0,   1, -1,  0  | 0  ]  KCL nodo 3
//  Row5 [0,  0,  1,   0,  1, -1  | 0  ]  KCL nodo 4
void sendGaussJordanCommands(String jsonData) {
    gaussData.enProceso = true;
    gaussResultCount = 0;
    for(int i = 0; i < 6; i++) gaussResults[i] = 0.0;

    double R1  = extractValue(jsonData, "\"R1\":");
    double R2  = extractValue(jsonData, "\"R2\":");
    double R3  = extractValue(jsonData, "\"R3\":");
    double R4  = extractValue(jsonData, "\"R4\":");
    double R5  = extractValue(jsonData, "\"R5\":");
    double R6  = extractValue(jsonData, "\"R6\":");
    double VCC = extractValue(jsonData, "\"VCC\":");

    Serial.printf("Gauss: R1=%.2f R2=%.2f R3=%.2f R4=%.2f R5=%.2f R6=%.2f VCC=%.2f\n",
                  R1, R2, R3, R4, R5, R6, VCC);

    char cmd[50];

    sendSlowln("MODO 2");
    delay(500);

    sendSlowln("RESET");
    delay(300);

    // === Fila 0: KVL malla 1  [R1, 0, R6, 0, 0, R5 | VCC] ===
    sprintf(cmd, "M 0 0 %.6f", R1);  sendSlowln(cmd); delay(200);
    sprintf(cmd, "M 0 2 %.6f", R6);  sendSlowln(cmd); delay(200);
    sprintf(cmd, "M 0 5 %.6f", R5);  sendSlowln(cmd); delay(200);
    sprintf(cmd, "V 0 %.6f",   VCC); sendSlowln(cmd); delay(200);

    // === Fila 1: KVL malla 2  [0, R2, R6, R3, R4, 0 | 0] ===
    sprintf(cmd, "M 1 1 %.6f", R2);  sendSlowln(cmd); delay(200);
    sprintf(cmd, "M 1 2 %.6f", R6);  sendSlowln(cmd); delay(200);
    sprintf(cmd, "M 1 3 %.6f", R3);  sendSlowln(cmd); delay(200);
    sprintf(cmd, "M 1 4 %.6f", R4);  sendSlowln(cmd); delay(200);

    // === Filas 2-5: KCL (coeficientes fijos 1/-1/0) ===
    sendSlowln("M 2 0 1");  delay(200);
    sendSlowln("M 2 1 -1"); delay(200);
    sendSlowln("M 2 2 -1"); delay(200);

    sendSlowln("M 3 1 1");  delay(200);
    sendSlowln("M 3 3 -1"); delay(200);

    sendSlowln("M 4 3 1");  delay(200);
    sendSlowln("M 4 4 -1"); delay(200);

    sendSlowln("M 5 2 1");  delay(200);
    sendSlowln("M 5 4 1");  delay(200);
    sendSlowln("M 5 5 -1"); delay(200);

    delay(200);
    sendSlowln("RESOLVER");

    Serial.println("Comandos Gauss-Jordan enviados al STM32");
}

// Función auxiliar para extraer valores del JSON
double extractValue(String json, String key) {
    int idx = json.indexOf(key);
    if(idx == -1) return 0;
    idx += key.length();
    
    String valueStr = "";
    while(idx < json.length() && (isdigit(json[idx]) || json[idx] == '.' || json[idx] == '-' || json[idx] == 'e' || json[idx] == 'E')) {
        valueStr += json[idx];
        idx++;
    }
    return valueStr.toDouble();
}

// ===== PROCESAR RESPUESTAS DEL STM32 =====
void processSTM32Response() {
    while(STM32Serial.available()) {
        char c = STM32Serial.read();
        
        if(c == '\n') {
            // Procesar línea completa
            parseSTM32Line(uartBuffer);
            uartBuffer = "";
        } else if(c != '\r') {
            uartBuffer += c;
        }
    }
}

void parseSTM32Line(String line) {
    Serial.println("STM32: " + line);

    // Detectar corrientes Gauss-Jordan: "  I1 = X.XXXXXX A"
    if(line.length() > 8 &&
       line.charAt(0) == ' ' && line.charAt(1) == ' ' && line.charAt(2) == 'I' &&
       line.indexOf(" = ") > 0 && line.indexOf(" A") > 0) {
        int numIdx = (int)(line.charAt(3) - '1');  // I1->0, I2->1, ...
        if(numIdx >= 0 && numIdx < 6) {
            int eqPos = line.indexOf(" = ") + 3;
            int aPos  = line.lastIndexOf(" A");
            if(aPos > eqPos) {
                String valStr = line.substring(eqPos, aPos);
                valStr.trim();
                gaussResults[numIdx] = valStr.toDouble();
                gaussResultCount++;
            }
        }
        // Forward current line to browser log
        String jlog = "{\"type\":\"gauss_log\",\"line\":\"" + line + "\"}";
        webSocket.broadcastTXT(jlog);
    }
    // Detectar éxito Gauss-Jordan: "ESTADO: ✓ SOLUCION ENCONTRADA"
    else if(line.indexOf("SOLUCION ENCONTRADA") >= 0) {
        gaussData.enProceso = false;
        String json = "{\"type\":\"gauss_result\"";
        for(int i = 0; i < 6; i++) {
            json += ",\"I" + String(i + 1) + "\":" + String(gaussResults[i], 6);
        }
        json += "}";
        webSocket.broadcastTXT(json);
        gaussResultCount = 0;
    }
    // Detectar iteraciones bisección: "  1  | 0.00000000 | 100.00000000 | ..."
    else if(line.indexOf("|") > 0 && line.length() > 50) {
        parseIteration(line);
    }
    // Detectar resultado bisección: "R = 63.245553203 Ohms"
    else if(line.indexOf("R = ") >= 0 && line.indexOf("Ohms") > 0) {
        parseResult(line);
    }
    // Detectar iteraciones: "Iteraciones: 12"
    else if(line.indexOf("Iteraciones:") >= 0) {
        int iter = line.substring(line.indexOf(":") + 1).toInt();
        currentCalc.iteraciones = iter;
    }
    // Detectar errores del STM32 → re-habilitar botones en el navegador
    else if(line.indexOf("ERROR:") >= 0 || line.indexOf("Sistema singular") >= 0 ||
            line.indexOf("No valido") >= 0 || line.indexOf("no valido") >= 0) {
        currentCalc.enProceso = false;
        gaussData.enProceso = false;
        String json = "{\"type\":\"error\",\"message\":\"" + line + "\"}";
        webSocket.broadcastTXT(json);
    }
}

void parseIteration(String line) {
    // Parsear línea de iteración (formato tabla)
    // Ejemplo: "  1  | 0.00000000 | 100.00000000 | 50.00000000 | 2500.00000000 | 50.00000000"
    
    int pipe1 = line.indexOf('|');
    int pipe2 = line.indexOf('|', pipe1 + 1);
    int pipe3 = line.indexOf('|', pipe2 + 1);
    int pipe4 = line.indexOf('|', pipe3 + 1);
    int pipe5 = line.indexOf('|', pipe4 + 1);
    
    if(pipe1 > 0 && pipe5 > 0) {
        String iterStr = line.substring(0, pipe1);
        String RcStr = line.substring(pipe3 + 1, pipe4);
        String fRStr = line.substring(pipe4 + 1, pipe5);
        String errorStr = line.substring(pipe5 + 1);
        
        int iter = iterStr.toInt();
        double R = RcStr.toDouble();
        double fR = fRStr.toDouble();
        double error = errorStr.toDouble();
        
        // Enviar por WebSocket
        String json = "{\"type\":\"iteration\",\"iter\":" + String(iter) + 
                      ",\"R\":" + String(R, 6) + 
                      ",\"fR\":" + String(fR, 6) + 
                      ",\"error\":" + String(error, 6) + "}";
        webSocket.broadcastTXT(json);
    }
}

void parseResult(String line) {
    // Parsear resultado: "R = 63.245553203 Ohms"
    int idx = line.indexOf("= ") + 2;
    int endIdx = line.indexOf(" Ohms");
    
    if(idx > 0 && endIdx > idx) {
        String RStr = line.substring(idx, endIdx);
        double R = RStr.toDouble();
        
        currentCalc.resultado = R;
        currentCalc.enProceso = false;
        
        // Calcular R teórica
        double Rtheory = 2.0 * sqrt(currentCalc.L / currentCalc.C);
        
        // Enviar resultado por WebSocket
        String json = "{\"type\":\"result\",\"R\":" + String(R, 6) + 
                      ",\"L\":" + String(currentCalc.L, 9) +
                      ",\"C\":" + String(currentCalc.C, 12) +
                      ",\"iterations\":" + String(currentCalc.iteraciones) +
                      ",\"cifras\":" + String(currentCalc.cifras) +
                      ",\"theory\":" + String(Rtheory, 6) + "}";
        webSocket.broadcastTXT(json);
    }
}

// Envía un string al STM32 caracter a caracter con delay para evitar
// corrupción por jitter de interrupciones WiFi en SoftwareSerial
void sendSlowln(const char* str) {
    while(*str) {
        STM32Serial.write(*str++);
        delay(5);  // 5ms entre chars: baud period=1.042ms, SoftwareSerial necesita margen
    }
    STM32Serial.write('\n');
    delay(5);
}

// ===== SETUP =====
void setup() {
    Serial.begin(115200);
    Serial.println("\n\n====================================");
    Serial.println("  ESP8266 NodeMCU V3 - Métodos Numéricos");
    Serial.println("  Bisección + Gauss-Jordan");
    Serial.println("=====================================");
    
    // Inicializar UART al STM32
    STM32Serial.begin(BAUD_RATE);
    
    // Inicializar matriz Gauss-Jordan a ceros
    for(int i = 0; i < 6; i++) {
        for(int j = 0; j < 7; j++) {
            gaussData.matriz[i][j] = 0.0;
        }
        gaussData.corrientes[i] = 0.0;
    }
    gaussData.enProceso = false;
    
    // Configurar WiFi en modo Access Point
    WiFi.softAP(ap_ssid, ap_password);
    IPAddress IP = WiFi.softAPIP();
    
    Serial.println("✓ Access Point creado");
    Serial.print("✓ SSID: ");
    Serial.println(ap_ssid);
    Serial.print("✓ Password: ");
    Serial.println(ap_password);
    Serial.print("✓ IP Address: http://");
    Serial.println(IP);
    Serial.println();
    Serial.println("Conecta tu dispositivo al WiFi y abre el navegador");
    
    /* Alternativa: Conectar a WiFi existente
    WiFi.begin(wifi_ssid, wifi_password);
    Serial.print("Conectando a WiFi");
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 20) {
        delay(500);
        Serial.print(".");
        attempts++;
    }
    if(WiFi.status() == WL_CONNECTED) {
        Serial.println("\n✓ WiFi conectado!");
        Serial.print("✓ IP: http://");
        Serial.println(WiFi.localIP());
    }
    */
    
    // Configurar servidor web
    server.on("/", handleRoot);
    server.onNotFound(handleNotFound);
    server.begin();
    
    // Iniciar WebSocket
    webSocket.begin();
    webSocket.onEvent(webSocketEvent);
    
    Serial.println("✓ Servidor web iniciado");
    Serial.println("✓ WebSocket listo en puerto 81");
    Serial.println("=====================================\n");
    
    // NOTA: La auto-ejecución fue eliminada porque causaba que el STM32 quedara
    // en el ciclo LCD al arrancar. Al presionar CALCULAR con el STM32 idle en su
    // main loop, todos los comandos (L, C, QQ0, T, INTERVALO, CIFRAS, EJECUTAR)
    // llegan correctamente sin perder bytes por overflow del buffer UART bare-metal.
    Serial.println(">>> STM32 listo. Esperando comandos desde el navegador...");
}

// ===== LOOP =====
void loop() {
    server.handleClient();
    webSocket.loop();
    
    // Procesar respuestas del STM32
    processSTM32Response();
    
    // NOTA: processSTM32Response() ya lee todo del UART
    // No necesitamos otro bucle aquí
    
    delay(2);
}
