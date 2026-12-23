/*
 * DOOM Raycaster Controller - Web Interface
 * Servidor web en ESP Node V3 para controlar STM32 DOOM Raycaster
 * 
 * Conexión:
 *   ESP GPIO12 (D6) → STM32 PA3 (RX UART2)
 *   ESP GPIO14 (D5) ← STM32 PA2 (TX UART2) [opcional]
 *   GND → GND (tierra común)
 * 
 * Uso:
 *   1. Carga este sketch en el ESP Node V3
 *   2. Conéctate a la red WiFi: DOOM_Raycaster (contraseña: doom12345)
 *   3. Abre http://192.168.4.1 en tu navegador
 *   4. Usa los botones para controlar el raycaster
 */

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <SoftwareSerial.h>

// ============================================================================
// CONFIGURACIÓN WIFI - Access Point (como en P1)
// ============================================================================

// Modo 1: Access Point (el ESP crea su propio WiFi)
const char* ap_ssid = "DOOM_Raycaster";
const char* ap_password = "doom12345";  // Mínimo 8 caracteres

// Modo 2: Conectar a WiFi existente (descomenta si prefieres)
// const char* wifi_ssid = "TU_WIFI";
// const char* wifi_password = "TU_PASSWORD";

// ============================================================================
// CONFIGURACIÓN SERIAL
// ============================================================================

#define STM32_TX 12  // D6 → PA3 (RX del STM32)
#define STM32_RX 14  // D5 ← PA2 (TX del STM32) - opcional
#define BAUD_RATE 9600

SoftwareSerial stm32Serial(STM32_RX, STM32_TX);
ESP8266WebServer server(80);

// ============================================================================
// PÁGINA WEB HTML
// ============================================================================

const char* html_page = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
    <title>DOOM Raycaster</title>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <style>
        * { margin: 0; padding: 0; box-sizing: border-box; }
        body {
            font-family: Arial;
            display: flex;
            justify-content: center;
            align-items: center;
            min-height: 100vh;
            background: #000;
            color: #0f0;
        }
        .container {
            text-align: center;
            background: #001100;
            padding: 20px;
            border: 2px solid #0f0;
            box-shadow: 0 0 20px #0f0;
            width: 100%;
            max-width: 400px;
        }
        h1 { color: #0f0; margin-bottom: 30px; font-size: 1.5em; }
        .joystick-area {
            display: grid;
            grid-template-columns: 1fr 1fr;
            gap: 20px;
            margin-bottom: 20px;
        }
        .joystick {
            width: 150px;
            height: 150px;
            border: 2px solid #0f0;
            border-radius: 50%;
            background: #002200;
            position: relative;
            margin: 0 auto;
            touch-action: none;
            user-select: none;
        }
        .joystick-knob {
            width: 50px;
            height: 50px;
            background: #0f0;
            border-radius: 50%;
            position: absolute;
            top: 50px;
            left: 50px;
            pointer-events: none;
            box-shadow: 0 0 10px #0f0;
        }
        .status { margin-top: 20px; padding: 15px; background: #002200; border: 1px solid #0f0; font-size: 0.9em; }
        
        #gameMode, #graphMode { width: 100%; }
        #graphMode h2 { color: #0f0; margin: 10px 0; font-size: 1.2em; }
        #graphMode p { margin: 5px 0; }
        #graphMode input { background: #003300; color: #0f0; border: 1px solid #0f0; }
        #result { font-size: 0.95em; }
    </style>
</head>
<body>
    <div class="container">
        <h1>DOOM RAYCASTER</h1>
        
        <div id="gameMode">
            <div class="joystick-area">
                <div id="joy1" class="joystick">
                    <div id="knob1" class="joystick-knob"></div>
                </div>
                <div id="joy2" class="joystick">
                    <div id="knob2" class="joystick-knob"></div>
                </div>
            </div>
            <button onclick="switchToGraphic()" style="width: 100%; margin-top: 10px; padding: 10px; font-size: 1.1em;">Graph Mode (G)</button>
        </div>
        
        <div id="graphMode" style="display:none;">
            <h2>RLC Transfer Function</h2>
            <p>H(s) = V0*wn² / (s² + 2*ζ*wn*s + wn²)</p>
            
            <div style="margin: 20px 0; background: #002200; padding: 15px; border-radius: 8px;">
                <label style="display: block; margin-bottom: 10px; font-weight: bold;">⏱️ Tiempo a Evaluar</label>
                
                <div style="display: flex; justify-content: center; gap: 15px; align-items: center; margin: 15px 0;">
                    <button onclick="decrementTime()" style="padding: 12px 20px; font-size: 1.2em; background: #FF3333; color: #fff; border: 2px solid #FF0000; border-radius: 8px; cursor: pointer; font-weight: bold; width: 60px;">
                        −
                    </button>
                    <div id="timeDisplay" style="background: #003300; padding: 12px 24px; border-radius: 8px; font-weight: bold; font-size: 1.2em; min-width: 100px; text-align: center; color: #0f0;">
                        1.00 ms
                    </div>
                    <button onclick="incrementTime()" style="padding: 12px 20px; font-size: 1.2em; background: #33FF33; color: #000; border: 2px solid #00FF00; border-radius: 8px; cursor: pointer; font-weight: bold; width: 60px;">
                        +
                    </button>
                </div>
                
                <div style="text-align: center; font-size: 0.85em; color: #0a0;">
                    Rango: 0.05 ms a 10 ms | Paso: 0.5 ms
                </div>
            </div>
            
            <button onclick="evaluatePoint()" style="width: 100%; padding: 10px; font-size: 1em; margin-bottom: 10px; background: #00FF00; color: #000; border: 2px solid #00FF00; cursor: pointer; font-weight: bold;">
                📍 Evaluar Punto
            </button>
            
            <div style="margin: 20px 0; background: #002200; padding: 15px; border-radius: 8px;">
                <label style="display: block; margin-bottom: 10px; font-weight: bold;">📊 Puntos de Muestreo Newton</label>
                <input type="range" id="pointsSlider" 
                       min="1" max="25" step="1" 
                       value="15"
                       style="width: 100%; height: 6px; cursor: pointer;"
                       oninput="updatePointsDisplay(this.value)">
                
                <div style="display: flex; justify-content: space-between; margin-top: 8px; font-size: 0.85em; color: #0a0;">
                    <span>Min: 1</span>
                    <span id="pointsDisplay" style="background: #003300; padding: 4px 12px; border-radius: 4px; font-weight: bold;">15 puntos</span>
                    <span>Max: 25</span>
                </div>
            </div>
            
            <button onclick="applyPoints()" style="width: 100%; padding: 10px; font-size: 1em; margin-bottom: 10px; background: #00FF00; color: #000; border: 2px solid #00FF00; cursor: pointer; font-weight: bold;">
                ✓ Aplicar Puntos
            </button>
            
            <div id="result" style="margin: 15px 0; padding: 10px; background: #002200; border: 1px solid #0f0; display:none;">
                <p>Time: <span id="resultTime">-</span>s</p>
                <p>Voltage: <span id="resultVoltage">-</span>V</p>
            </div>
            
            <button onclick="switchToGame()" style="width: 100%; padding: 10px; font-size: 1em;">Back to Game (Q)</button>
        </div>
        
        <div class="status">
            <p id="status">Ready</p>
        </div>
    </div>
    <script>
        let lastCmd = ' ';
        let activeCmd = ' ';
        let cmdInterval = null;
        
        function initJoystick(joyId, knobId, isMovement) {
            const joy = document.getElementById(joyId);
            const knob = document.getElementById(knobId);
            let active = false;
            
            function handleStart(e) {
                active = true;
                e.preventDefault();
                updateJoystick(e);
            }
            
            function handleMove(e) {
                if (active) {
                    e.preventDefault();
                    updateJoystick(e);
                }
            }
            
            function handleEnd(e) {
                active = false;
                knob.style.top = '50px';
                knob.style.left = '50px';
                activeCmd = ' ';
                if (lastCmd != ' ') {
                    sendCmd(' ');
                    lastCmd = ' ';
                }
            }
            
            function updateJoystick(e) {
                const touch = e.touches ? e.touches[0] : e;
                const rect = joy.getBoundingClientRect();
                const centerX = rect.width / 2;
                const centerY = rect.height / 2;
                const x = touch.clientX - rect.left - centerX;
                const y = touch.clientY - rect.top - centerY;
                
                const distance = Math.sqrt(x*x + y*y);
                const maxDist = 50;
                const angle = Math.atan2(y, x);
                
                let newX = x, newY = y;
                if (distance > maxDist) {
                    newX = Math.cos(angle) * maxDist;
                    newY = Math.sin(angle) * maxDist;
                }
                
                knob.style.left = (centerX - 25 + newX) + 'px';
                knob.style.top = (centerY - 25 + newY) + 'px';
                
                let cmd = ' ';
                if (distance > 15) {
                    if (isMovement) {
                        if (Math.abs(y) > Math.abs(x)) {
                            cmd = (y > 0) ? 'S' : 'W';
                        } else {
                            cmd = (x > 0) ? 'A' : 'D';
                        }
                    } else {
                        cmd = (angle > -Math.PI/4 && angle < Math.PI/4) ? 'D' : 
                              (angle >= Math.PI/4 && angle < 3*Math.PI/4) ? 'S' :
                              (angle >= 3*Math.PI/4 || angle < -3*Math.PI/4) ? 'A' : 'W';
                    }
                }
                
                activeCmd = cmd;
                if (cmd != lastCmd) {
                    sendCmd(cmd);
                    lastCmd = cmd;
                }
            }
            
            joy.addEventListener('mousedown', handleStart);
            joy.addEventListener('mousemove', handleMove);
            joy.addEventListener('mouseup', handleEnd);
            joy.addEventListener('mouseleave', handleEnd);
            
            joy.addEventListener('touchstart', handleStart);
            joy.addEventListener('touchmove', handleMove);
            joy.addEventListener('touchend', handleEnd);
        }
        
        function sendCmd(c) {
            fetch('/cmd?c=' + c)
                .then(r => r.text())
                .then(() => {
                    document.getElementById('status').textContent = 'Cmd: ' + c;
                })
                .catch(() => {});
        }
        
        setInterval(() => {
            if (activeCmd != ' ') {
                sendCmd(activeCmd);
            }
        }, 150);
        
        initJoystick('joy1', 'knob1', true);
        initJoystick('joy2', 'knob2', false);
        
        // Funciones para modo gráfica
        function switchToGraphic() {
            document.getElementById('gameMode').style.display = 'none';
            document.getElementById('graphMode').style.display = 'block';
            sendCmd('G');
        }
        
        function switchToGame() {
            document.getElementById('gameMode').style.display = 'block';
            document.getElementById('graphMode').style.display = 'none';
            document.getElementById('result').style.display = 'none';
            sendCmd('Z');
        }
        
        // Variable global para tiempo actual (en segundos)
        let currentTime = 0.001;  // 1 ms inicial
        const MIN_TIME = 0.00005;  // 0.05 ms
        const MAX_TIME = 0.010;    // 10 ms
        const TIME_STEP = 0.0005;  // 0.5 ms por click
        
        function updateTimeDisplay() {
            const ms = currentTime * 1000;
            document.getElementById('timeDisplay').textContent = ms.toFixed(2) + ' ms';
        }
        
        function incrementTime() {
            currentTime += TIME_STEP;
            if (currentTime > MAX_TIME) currentTime = MAX_TIME;
            
            updateTimeDisplay();
            sendTimeCommand();
        }
        
        function decrementTime() {
            currentTime -= TIME_STEP;
            if (currentTime < MIN_TIME) currentTime = MIN_TIME;
            
            updateTimeDisplay();
            sendTimeCommand();
        }
        
        function sendTimeCommand() {
            // Enviar el tiempo como decimal con Enter
            sendCmd(currentTime.toFixed(6));
            document.getElementById('status').textContent = 'Evaluando t = ' + currentTime.toFixed(6) + ' s (' + (currentTime * 1000).toFixed(2) + ' ms)';
        }
        
        function updatePointsDisplay(value) {
            const points = parseInt(value);
            document.getElementById('pointsDisplay').textContent = points + ' puntos';
        }
        
        function applyPoints() {
            const points = parseInt(document.getElementById('pointsSlider').value);
            
            // Validar rango
            if (points < 1 || points > 25) {
                alert('Valor fuera de rango: ' + points + '\nRango válido: 1 a 25 puntos');
                return;
            }
            
            // Convertir número a letra: 1→A, 2→B, ..., 25→Y
            const cmd = String.fromCharCode(64 + points);  // 64+'A'=65, so 64+1=65='A'
            sendCmd(cmd);
            document.getElementById('status').textContent = 'Aplicando ' + points + ' puntos de muestreo';
        }
        
        // Enter en slider (opcional)
        document.addEventListener('keypress', function(e) {
            if (e.key === 'Enter' && document.getElementById('graphMode').style.display !== 'none') {
                evaluatePoint();
            }
        });
    </script>
</body>
</html>
)rawliteral";

// ============================================================================
// MANEJADORES WEB
// ============================================================================

void handleRoot() {
    server.send(200, "text/html", html_page);
}

void handleCommand() {
    if (server.hasArg("c")) {
        String cmd = server.arg("c");
        
        // Nuevo protocolo mejorado:
        // - Caracteres especiales para cada comando (sin terminador)
        // - Letras A-Y para puntos (1-25)
        // - Números y punto para tiempo
        // - + y - para incrementar/decrementar tiempo
        
        if (cmd == "W" || cmd == "A" || cmd == "S" || cmd == "D" || 
            cmd == "G" || cmd == "Z" || cmd == "+" || cmd == "-") {
            // Comandos simples: enviar directo (incluyendo +/-)
            stm32Serial.write(cmd.c_str()[0]);
        } 
        else if (cmd.length() == 1 && cmd[0] >= 'A' && cmd[0] <= 'Y') {
            // Puntos: A-Y (1-25)
            stm32Serial.write(cmd.c_str()[0]);
        }
        else {
            // Asumir que es un número de tiempo (ej: "0.005")
            // Enviar tal cual, STM32 lo procesa con Enter/Return
            stm32Serial.print(cmd);
            stm32Serial.write('\r');  // Enter para finalizar
        }
        
        stm32Serial.flush();
        
        // Respuesta al cliente
        server.send(200, "text/plain", "OK");
        
        // Debug
        Serial.print("CMD: ");
        Serial.println(cmd);
    } else {
        server.send(400, "text/plain", "Error");
    }
}

// ============================================================================
// SETUP
// ============================================================================

void setup() {
    Serial.begin(115200);
    delay(100);
    
    Serial.println("\n\n");
    Serial.println("╔══════════════════════════════════════════════════════════╗");
    Serial.println("║        DOOM RAYCASTER - ESP Node V3 Controller          ║");
    Serial.println("╚══════════════════════════════════════════════════════════╝");
    
    // Iniciar UART al STM32
    stm32Serial.begin(BAUD_RATE);
    Serial.println("[UART] Iniciado a 9600 baud (GPIO12→PA3)");
    
    // Modo 1: Access Point (como en P1)
    Serial.println("[WiFi] Iniciando Access Point...");
    WiFi.mode(WIFI_AP);
    WiFi.softAP(ap_ssid, ap_password);
    
    Serial.print("[AP] SSID: ");
    Serial.println(ap_ssid);
    Serial.print("[AP] Contraseña: ");
    Serial.println(ap_password);
    Serial.print("[IP] http://");
    Serial.println(WiFi.softAPIP());
    
    // Descomentar las siguientes líneas si prefieres conectar a WiFi existente:
    /*
    Serial.print("[WiFi] Conectando a: ");
    Serial.println(wifi_ssid);
    
    WiFi.begin(wifi_ssid, wifi_password);
    
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 20) {
        delay(500);
        Serial.print(".");
        attempts++;
    }
    
    if (WiFi.status() == WL_CONNECTED) {
        Serial.println(" ✓ Conectado!");
        Serial.print("[IP] http://");
        Serial.println(WiFi.localIP());
    } else {
        Serial.println(" ✗ Fallo");
    }
    */
    
    // Configurar servidor web
    server.on("/", handleRoot);
    server.on("/cmd", handleCommand);
    server.begin();
    
    Serial.println("[Web] Servidor iniciado en puerto 80");
    Serial.println("═══════════════════════════════════════════════════════════");
}

// ============================================================================
// LOOP
// ============================================================================

void loop() {
    server.handleClient();
    
    // Leer respuesta del STM32 (echo)
    if (stm32Serial.available()) {
        char ch = stm32Serial.read();
        Serial.print("[STM32] Echo: ");
        Serial.println(ch);
    }
}
