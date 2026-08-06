/**
 * @file esp32_nodemcu_vrms_client.ino
 * @brief Cliente NodeMCU V3 (ESP8266) para V_RMS - P3
 * 
 * Este código ejecuta en el ESP NodeMCU V3 y permite:
 * 1. Capturar amplitud para Simpson 1/3 desde celular/web
 * 2. Seleccionar ejecución Simpson o Ralston
 * 3. Enviar el comando al STM32F411 por UART
 * 4. Mostrar solo estado; los resultados quedan en la TFT de la Blackpill
 * 
 * Ecuación: v(t) = -1.8708*sin(2*t) + 2*sin(1.8708*t)
 * V_RMS = sqrt((1/T) * integral(v^2 dt))
 * 
 * Conexión:
 *   ESP D6 (GPIO12) → STM32 PA3 (USART2_RX)
 *   ESP D5 (GPIO14) ← STM32 PA2 (USART2_TX)
 *   GND → GND
 */

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <SoftwareSerial.h>
#include <ArduinoJson.h>

/* ============================================================================
 * CONFIGURACIÓN WIFI - Access Point (como en P1/P2)
 * ============================================================================ */

// Modo 1: Access Point (el ESP crea su propio WiFi)
const char* ap_ssid = "P3_VRMS_Calculator";
const char* ap_password = "vrms12345";  // Mínimo 8 caracteres

// Modo 2: Conectar a WiFi existente (descomenta si prefieres)
// const char* wifi_ssid = "TU_WIFI";
// const char* wifi_password = "TU_PASSWORD";

/* ============================================================================
 * CONFIGURACIÓN UART - Comunicación con STM32
 * ============================================================================ */

#define STM32_RX 14  // D5 (GPIO14) ← STM32 PA2 (USART2 TX)
#define STM32_TX 12  // D6 (GPIO12) → STM32 PA3 (USART2 RX)
#define BAUD_RATE 9600

SoftwareSerial STM32Serial(STM32_RX, STM32_TX);
ESP8266WebServer server(80);

/* ============================================================================
 * ESTRUCTURAS DE DATOS
 * ============================================================================ */

typedef struct {
    String metodo;        // "XOR" (método fijo)
} parametros_vrms_t;

typedef struct {
    bool xor_learned;     // Si la XOR convergió
    uint32_t xor_iterations; // Número de iteraciones
    float xor_final_loss; // Pérdida final
    float xor_out00;      // XOR(0,0)
    float xor_out01;      // XOR(0,1)
    float xor_out10;      // XOR(1,0)
    float xor_out11;      // XOR(1,1)
} resultado_vrms_t;

/* ============================================================================
 * VARIABLES GLOBALES
 * ============================================================================ */

parametros_vrms_t params_actual = {
    .metodo = "XOR"
};

resultado_vrms_t ultimo_resultado = {0};
bool encontro_resultado = false;

String uart_buffer = "";
volatile bool nuevo_resultado = false;
uint16_t xor_progress_epoch = 0;
float xor_progress_loss = 0.0f;

// Historial para gráfica
struct {
    float vrms_valores[10];
    uint32_t intervalos_valores[10];
    int count;
} historial = {0};

/* ============================================================================
 * FUNCIONES UART - Comunicación con STM32
 * ============================================================================ */

/**
 * Lee línea completa del STM32 con timeout
 */
String leer_linea_stm32(uint32_t timeout_ms = 3000) {
    String linea = "";
    uint32_t inicio = millis();
    
    while (millis() - inicio < timeout_ms) {
        if (STM32Serial.available()) {
            char c = STM32Serial.read();
            
            if (c == '\n') {
                return linea;
            }
            
            if (c >= 32 && c <= 126) {  // Caracteres imprimibles
                linea += c;
            }
        }
        yield();  // Permitir que el WiFi funcione
    }
    
    return "";  // Timeout
}

/**
 * Envía comando al STM32
 */
void enviar_comando_stm32(const char* cmd) {
    STM32Serial.println(cmd);
    delay(50);
    
    Serial.print("[ESP→STM32] ");
    Serial.println(cmd);
}

/**
 * Envía parámetros al STM32 según método elegido
 */
void enviar_parametros_vrms(const parametros_vrms_t *params) {
    Serial.println("\n📤 Iniciando entrenamiento XOR...");
    
    // Limpiar buffer UART
    while (STM32Serial.available()) {
        STM32Serial.read();
    }
    delay(100);
    
    // Solo enviar comando para entrenar XOR (valores por defecto internos)
    enviar_comando_stm32("CALC_XOR");
    
    // Leer respuesta
    Serial.println("⏳ Entrenando...");
    
    int intentos_lectura = 0;
    ultimo_resultado.xor_learned = false;
    
    int max_intentos = 500;

    while (intentos_lectura < max_intentos) {
        String linea = leer_linea_stm32(500);
        
        if (linea.length() > 0) {
            Serial.print("[STM32→ESP] ");
            Serial.println(linea);
            
            if (linea.indexOf("XOR_PROG=") >= 0) {
                // Mostrar progreso en serie, pero ignorar en la UI
                continue;
            }
            else if (linea.indexOf("XOR_DONE=") >= 0) {
                int pos = linea.indexOf("LOSS:");
                int pos2 = linea.indexOf(",", pos);
                if (pos >= 0 && pos2 > pos) {
                    String loss_str = linea.substring(pos + 5, pos2);
                    ultimo_resultado.xor_final_loss = loss_str.toFloat();
                }
                
                int pos3 = linea.indexOf("ITER:");
                int pos4 = linea.indexOf(",", pos3);
                if (pos3 >= 0) {
                    String iter_str = linea.substring(pos3 + 5);
                    ultimo_resultado.xor_iterations = strtoul(iter_str.c_str(), NULL, 10);
                }
                
                ultimo_resultado.xor_learned = (linea.indexOf("OK:1") >= 0);
                encontro_resultado = true;
            }
            else if (linea.indexOf("XOR_OUT=") >= 0) {
                int pos[4] = {
                    linea.indexOf("00:"),
                    linea.indexOf("01:"),
                    linea.indexOf("10:"),
                    linea.indexOf("11:")
                };
                
                if (pos[0] >= 0) ultimo_resultado.xor_out00 = linea.substring(pos[0] + 3, pos[1] - 1).toFloat();
                if (pos[1] >= 0) ultimo_resultado.xor_out01 = linea.substring(pos[1] + 3, pos[2] - 1).toFloat();
                if (pos[2] >= 0) ultimo_resultado.xor_out10 = linea.substring(pos[2] + 3, pos[3] - 1).toFloat();
                if (pos[3] >= 0) ultimo_resultado.xor_out11 = linea.substring(pos[3] + 3).toFloat();
                
                encontro_resultado = true;
                break;
            }
        } else {
            intentos_lectura++;
        }
    }

    nuevo_resultado = true;
}

/* ============================================================================
 * PÁGINAS WEB - Almacenadas en PROGMEM (Flash)
 * ============================================================================ */

// HTML almacenado en memoria Flash para ahorrar RAM
const char HTML_PAGE[] PROGMEM = R"===(
<!DOCTYPE html>
<html>
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>V_RMS Calculator - P3</title>
    <style>
        * { margin: 0; padding: 0; box-sizing: border-box; }
        body {
            font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            min-height: 100vh;
            padding: 20px;
        }
        .container {
            max-width: 900px;
            margin: 0 auto;
            background: white;
            border-radius: 15px;
            box-shadow: 0 20px 60px rgba(0,0,0,0.3);
            padding: 30px;
        }
        h1 {
            color: #333;
            text-align: center;
            margin-bottom: 10px;
            font-size: 2em;
        }
        .subtitle {
            text-align: center;
            color: #666;
            margin-bottom: 30px;
            font-size: 0.95em;
        }
        .grid {
            display: grid;
            grid-template-columns: 1fr 1fr;
            gap: 20px;
            margin-bottom: 20px;
        }
        @media (max-width: 600px) {
            .grid { grid-template-columns: 1fr; }
        }
        .form-group {
            display: flex;
            flex-direction: column;
        }
        label {
            font-weight: 600;
            color: #333;
            margin-bottom: 8px;
            font-size: 0.95em;
        }
        input[type="number"], select {
            padding: 12px;
            border: 2px solid #e0e0e0;
            border-radius: 8px;
            font-size: 1em;
            transition: border-color 0.3s;
        }
        input[type="number"]:focus, select:focus {
            outline: none;
            border-color: #667eea;
            box-shadow: 0 0 0 3px rgba(102, 126, 234, 0.1);
        }
        .button-group {
            display: flex;
            gap: 10px;
            margin-bottom: 20px;
        }
        button {
            flex: 1;
            padding: 14px 20px;
            border: none;
            border-radius: 8px;
            font-size: 1em;
            font-weight: 600;
            cursor: pointer;
            transition: all 0.3s;
        }
        .btn-calcular {
            background: #667eea;
            color: white;
        }
        .btn-calcular:hover {
            background: #5568d3;
            transform: translateY(-2px);
            box-shadow: 0 10px 20px rgba(102, 126, 234, 0.3);
        }
        .btn-limpiar {
            background: #f0f0f0;
            color: #333;
        }
        .btn-limpiar:hover {
            background: #e0e0e0;
        }
        .resultado {
            background: linear-gradient(135deg, #e8f5e9 0%, #f1f8e9 100%);
            border-left: 5px solid #4caf50;
            padding: 20px;
            border-radius: 8px;
            margin-bottom: 20px;
            display: none;
        }
        .resultado.error {
            background: linear-gradient(135deg, #ffebee 0%, #fff3e0 100%);
            border-left-color: #f44336;
        }
        .resultado.warning {
            background: linear-gradient(135deg, #fff3e0 0%, #fff8e1 100%);
            border-left-color: #ff9800;
        }
        .resultado h3 {
            margin-bottom: 10px;
            color: #333;
        }
        .result-table {
            width: 100%;
            border-collapse: collapse;
            margin-top: 10px;
        }
        .result-table td {
            padding: 12px;
            border-bottom: 1px solid #ddd;
        }
        .result-table tr:first-child td {
            font-weight: 600;
            background: rgba(102, 126, 234, 0.05);
        }
        .highlight {
            background: #fff59d;
            padding: 4px 8px;
            border-radius: 4px;
            font-weight: 700;
            color: #d32f2f;
        }
        .status-indicator {
            display: inline-block;
            width: 12px;
            height: 12px;
            border-radius: 50%;
            margin-right: 8px;
        }
        .status-ok { background: #4caf50; }
        .status-error { background: #f44336; }
        .status-wait { background: #ff9800; animation: pulse 1s infinite; }
        @keyframes pulse {
            0%, 100% { opacity: 1; }
            50% { opacity: 0.5; }
        }
        .info-box {
            background: #f5f5f5;
            border-radius: 8px;
            padding: 15px;
            margin-top: 20px;
            font-size: 0.9em;
            color: #666;
            line-height: 1.6;
        }
    </style>
</head>
<body>
    <div class="container">
        <h1>Red Neuronal XOR - Entrenador</h1>
        <div class="subtitle">Entrenar red XOR y visualizar progreso en la TFT</div>
        
        <div class="grid">
            <div class="form-group">
                <label>Metodo:</label>
                <select id="metodo" onchange="actualizarMetodo()">
                    <option value="XOR" selected>Red Neuronal XOR (2 capas)</option>
                </select>
            </div>

            <div class="form-group" id="amp_group" style="display:none;">
                <label>Amplitud A:</label>
                <input type="number" id="amplitud" value="1.0" step="0.1" min="0">
                <small style="color:#999; margin-top:3px;">(no usado)</small>
            </div>

            <div class="form-group" id="xor_lr_group" style="display:none;">
                <label>Learning Rate (XOR):</label>
                <input type="number" id="xor_lr" value="0.20" step="0.01" min="0.01" max="2.0">
            </div>

            <div class="form-group" id="xor_epochs_group" style="display:none;">
                <label>Epocas (XOR):</label>
                <input type="number" id="xor_epochs" value="4000" step="100" min="100" max="30000">
            </div>

            <div class="form-group" id="xor_plot_group" style="display:none;">
                <label>Reporte cada N epocas:</label>
                <input type="number" id="xor_plot_every" value="20" step="1" min="1" max="2000">
            </div>
        </div>
        
        <div class="button-group">
            <button class="btn-calcular" onclick="calcular()">Ejecutar</button>
            <button class="btn-limpiar" onclick="limpiar()">Limpiar</button>
        </div>
        
        <div id="estado"></div>
        <div id="resultado"></div>
        
        <div class="info-box">
            <strong>XOR:</strong> Red neuronal de 2 capas (sigmoid) entrenada por backprop; el STM32 entrena y reporta progreso.
        </div>
    </div>

    <script>
        async function calcular() {
            const estado = document.getElementById('estado');
            const resultado = document.getElementById('resultado');
            const metodo = document.getElementById('metodo').value;
            
            estado.innerHTML = '<div class="resultado warning"><h3><span class="status-indicator status-wait"></span>Enviando a STM32...</h3></div>';
            resultado.innerHTML = '';
            
            const params = {
                metodo: metodo,
                amplitude: parseFloat(document.getElementById('amplitud').value),
                xor_lr: parseFloat(document.getElementById('xor_lr').value),
                xor_epochs: parseInt(document.getElementById('xor_epochs').value),
                xor_plot_every: parseInt(document.getElementById('xor_plot_every').value)
            };
            
            try {
                const response = await fetch('/calcular', {
                    method: 'POST',
                    headers: { 'Content-Type': 'application/json' },
                    body: JSON.stringify(params)
                });
                
                const data = await response.json();
                
                if (data.error) {
                    estado.innerHTML = '<div class="resultado error"><h3><span class="status-indicator status-error"></span>Error: ' + data.error + '</h3></div>';
                } else if (data.valido) {
                    estado.innerHTML = '<div class="resultado"><h3><span class="status-indicator status-ok"></span>Calculo completado exitosamente</h3></div>';
                    
                    let html = '<div class="resultado"><table class="result-table">';
                    html += '<tr><td>Metodo</td><td>' + data.metodo + '</td></tr>';
                    if (data.metodo === 'SIMPSON') {
                        html += '<tr><td>Amplitud</td><td>' + params.amplitude.toFixed(4) + '</td></tr>';
                    }

                    if (data.metodo === 'SIMPSON') {
                        html += '<tr style="background:rgba(102,126,234,0.15); font-weight:bold;">';
                        html += '<td>V_RMS Calculado</td><td><span class="highlight">' + data.vrms.toFixed(8) + ' V</span></td></tr>';
                        html += '<tr><td>Integral(v²dt)</td><td>' + data.integral_v2.toFixed(6) + '</td></tr>';
                    } else {
                        html += '<tr style="background:rgba(102,126,234,0.15); font-weight:bold;">';
                        html += '<td>q(50) (Ralston)</td><td><span class="highlight">' + data.y_final.toFixed(8) + '</span></td></tr>';
                    }

                    if (data.metodo === 'XOR') {
                        html += '<tr style="background:rgba(102,126,234,0.15); font-weight:bold;">';
                        html += '<td>Loss final</td><td><span class="highlight">' + data.loss_final.toFixed(6) + '</span></td></tr>';
                        html += '<tr><td>Epocas ejecutadas</td><td>' + data.xor_epochs_done + '</td></tr>';
                        html += '<tr><td>Convergencia</td><td>' + (data.xor_learned ? 'LEARNED' : 'PARTIAL') + '</td></tr>';
                        html += '<tr><td>XOR(0,0)</td><td>' + data.xor_out00.toFixed(4) + '</td></tr>';
                        html += '<tr><td>XOR(0,1)</td><td>' + data.xor_out01.toFixed(4) + '</td></tr>';
                        html += '<tr><td>XOR(1,0)</td><td>' + data.xor_out10.toFixed(4) + '</td></tr>';
                        html += '<tr><td>XOR(1,1)</td><td>' + data.xor_out11.toFixed(4) + '</td></tr>';
                        html += '<tr><td>Ultimo progreso</td><td>E=' + data.xor_progress_epoch + ', Loss=' + data.xor_progress_loss.toFixed(6) + '</td></tr>';
                    }

                    if (data.error_percent !== undefined) {
                        html += '<tr><td>Error Estimado</td><td>' + data.error_percent.toFixed(6) + ' %</td></tr>';
                    }
                    html += '</table></div>';
                    resultado.innerHTML = html;
                } else {
                    estado.innerHTML = '<div class="resultado error"><h3><span class="status-indicator status-error"></span>STM32 no respondio correctamente</h3></div>';
                }
            } catch (err) {
                estado.innerHTML = '<div class="resultado error"><h3><span class="status-indicator status-error"></span>Error de conexion: ' + err.message + '</h3></div>';
            }
        }
        
        function limpiar() {
            document.getElementById('estado').innerHTML = '';
            document.getElementById('resultado').innerHTML = '';
        }

        function actualizarMetodo() {
            const metodo = document.getElementById('metodo').value;
            const ampGroup = document.getElementById('amp_group');
            const xorLr = document.getElementById('xor_lr_group');
            const xorEpochs = document.getElementById('xor_epochs_group');
            const xorPlot = document.getElementById('xor_plot_group');

            ampGroup.style.display = metodo === 'SIMPSON' ? 'flex' : 'none';
            xorLr.style.display = metodo === 'XOR' ? 'flex' : 'none';
            xorEpochs.style.display = metodo === 'XOR' ? 'flex' : 'none';
            xorPlot.style.display = metodo === 'XOR' ? 'flex' : 'none';
        }
        
        document.addEventListener('keypress', function(e) {
            if (e.key === 'Enter') calcular();
        });

        actualizarMetodo();
    </script>
</body>
</html>
)===";

/**
 * Página principal con formulario
 */
void pagina_principal() {
    String html = String(reinterpret_cast<const __FlashStringHelper*>(HTML_PAGE));
    server.send(200, "text/html", html);
}

/**
 * Endpoint POST para calcular
 */
void endpoint_calcular() {
    if (server.method() != HTTP_POST) {
        server.send(405, "application/json", "{\"error\":\"Metodo no permitido\"}");
        return;
    }
    
    // Parsear JSON
    StaticJsonDocument<256> doc;
    DeserializationError error = deserializeJson(doc, server.arg("plain"));
    
    if (error) {
        server.send(400, "application/json", "{\"error\":\"JSON invalido\"}");
        return;
    }
    
    // Fijar metodo a XOR
    params_actual.metodo = "XOR";
    
    // Enviar parámetros al STM32
    enviar_parametros_vrms(&params_actual);
    
    // Preparar respuesta
    StaticJsonDocument<512> respuesta;
    
    if (encontro_resultado) {
        respuesta["metodo"] = "XOR";
        respuesta["valido"] = true;
        respuesta["loss_final"] = ultimo_resultado.xor_final_loss;
        respuesta["xor_learned"] = ultimo_resultado.xor_learned;
        respuesta["xor_iterations"] = ultimo_resultado.xor_iterations;
        respuesta["xor_out00"] = ultimo_resultado.xor_out00;
        respuesta["xor_out01"] = ultimo_resultado.xor_out01;
        respuesta["xor_out10"] = ultimo_resultado.xor_out10;
        respuesta["xor_out11"] = ultimo_resultado.xor_out11;
    } else {
        respuesta["error"] = "No se recibio respuesta del STM32";
        respuesta["valido"] = false;
    }
    
    String response;
    serializeJson(respuesta, response);
    server.send(200, "application/json", response);
}

/**
 * Endpoint de estado del sistema
 */
void endpoint_status() {
    StaticJsonDocument<256> json;
    json["esp_estado"] = "activo";
    json["stm32_conectado"] = encontro_resultado;
    json["ultimo_loss"] = ultimo_resultado.xor_final_loss;
    json["ultimo_metodo"] = params_actual.metodo;
    json["xor_iterations"] = ultimo_resultado.xor_iterations;
    json["xor_learned"] = ultimo_resultado.xor_learned;
    
    String response;
    serializeJson(json, response);
    server.send(200, "application/json", response);
}

/* ============================================================================
 * SETUP - Inicialización
 * ============================================================================ */

void setup() {
    Serial.begin(115200);
    delay(1000);
    
    Serial.println("\n\n╔══════════════════════════════════════════╗");
    Serial.println("║  NodeMCU V3 - V_RMS Calculator (P3)     ║");
    Serial.println("║  Comunicando con STM32F411 Blackpill    ║");
    Serial.println("╚══════════════════════════════════════════╝\n");
    
    // Inicializar UART hacia STM32 (SoftwareSerial en ESP8266)
    // Nota: los pines ya están definidos en el constructor de SoftwareSerial
    STM32Serial.begin(9600);
    delay(500);
    
    // Iniciar Access Point
    Serial.println("📶 Iniciando Access Point...");
    WiFi.mode(WIFI_AP);
    WiFi.softAP(ap_ssid, ap_password);
    
    IPAddress apIP = WiFi.softAPIP();
    Serial.print("✓ Access Point iniciado: ");
    Serial.println(ap_ssid);
    Serial.print("🌐 IP del ESP: http://");
    Serial.println(apIP);
    Serial.print("📳 Contraseña: ");
    Serial.println(ap_password);
    
    // Configurar servidor web
    server.on("/", pagina_principal);
    server.on("/calcular", endpoint_calcular);
    server.on("/status", endpoint_status);
    
    server.begin();
    Serial.println("✓ Servidor web iniciado\n");
    
    // Conectar con STM32
    delay(1000);
    Serial.println("📤 Enviando comando de bienvenida al STM32...\n");
    enviar_comando_stm32("HELLO");
    
    // Leer respuesta inicial
    delay(500);
    while (STM32Serial.available()) {
        Serial.write(STM32Serial.read());
    }
    
    Serial.println("\n✓ Sistema listo para recibir comandos\n");
}

/* ============================================================================
 * LOOP - Procesamiento principal
 * ============================================================================ */

void loop() {
    // Procesar peticiones HTTP
    server.handleClient();
    
    // Leer datos del STM32
    while (STM32Serial.available()) {
        char c = STM32Serial.read();
        
        if (c == '\n') {
            if (uart_buffer.length() > 0) {
                Serial.print("📥 [STM32] ");
                Serial.println(uart_buffer);
                uart_buffer = "";
            }
        } else if (c >= 32 && c <= 126) {
            uart_buffer += c;
        }
    }
    
    delay(10);
}
