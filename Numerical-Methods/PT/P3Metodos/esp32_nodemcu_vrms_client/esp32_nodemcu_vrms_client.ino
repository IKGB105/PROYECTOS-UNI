/**
 * @file esp32_nodemcu_vrms_client.ino
 * @brief Cliente NodeMCU V3 (ESP8266) para V_RMS - P3
 * 
 * Este código ejecuta en el ESP NodeMCU V3 y permite:
 * 1. Capturar amplitud para Simpson 1/3 desde celular/web
 * 2. Seleccionar metodo y vista (resultado o grafica)
 * 3. Enviar el comando al STM32F411 por UART
 * 4. Mostrar resultados y grafica en la TFT de la Blackpill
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
    float amplitude;      // Amplitud de la señal para Simpson
    String metodo;        // "SIMPSON" o "RALSTON"
    String vista;         // "RESULT" o "GRAPH"
    float y0;             // Condición inicial para Ralston
    float ralston_h;      // Paso para Ralston
    float ralston_tf;     // Tiempo final para Ralston
    uint16_t newton_points;
    float newton_tq;
    float bisection_a;
    float bisection_b;
    float gauss_scale;
    String gauss_matrix;
} parametros_vrms_t;

typedef struct {
    float vrms;           // Voltaje RMS calculado (V)
    float integral_v2;    // Valor de integral(v^2 dt)
    float periodo;        // Período de integración
    uint32_t intervalos;  // Intervalos usados
    float error;          // Error estimado
    bool valido;          // Indica si el resultado es válido
} resultado_vrms_t;

/* ============================================================================
 * VARIABLES GLOBALES
 * ============================================================================ */

parametros_vrms_t params_actual = {
    .amplitude = 1.0f,
    .metodo = "SIMPSON",
    .vista = "RESULT",
    .y0 = 0.0f,
    .ralston_h = 0.1f,
    .ralston_tf = 50.0f,
    .newton_points = 20,
    .newton_tq = 0.005f,
    .bisection_a = 0.0f,
    .bisection_b = 100.0f,
    .gauss_scale = 1.0f,
    .gauss_matrix = "10,-1,2,0,0,0,14\n-1,11,-1,3,0,0,30\n2,-1,10,-1,0,0,26\n0,3,-1,8,-2,0,25\n0,0,0,-2,6,-1,16\n0,0,0,0,-1,5,25"
};

resultado_vrms_t ultimo_resultado = {0};

String uart_buffer = "";
volatile bool nuevo_resultado = false;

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
    char buffer[128];
    
    Serial.println("\n📤 Enviando parámetros al STM32...");
    
    // Limpiar buffer UART
    while (STM32Serial.available()) {
        STM32Serial.read();
    }
    delay(100);
    
    // Enviar método
    snprintf(buffer, sizeof(buffer), "METHOD=%s", params->metodo.c_str());
    enviar_comando_stm32(buffer);
    delay(100);

    // Enviar vista elegida en el menu
    snprintf(buffer, sizeof(buffer), "VIEW=%s", params->vista.c_str());
    enviar_comando_stm32(buffer);
    delay(100);
    
    // Disparar el cálculo correcto en el STM32 según el método seleccionado
    if (params->metodo == "SIMPSON") {
        snprintf(buffer, sizeof(buffer), "A=%.6f", params->amplitude);
        enviar_comando_stm32(buffer);
        delay(100);
        enviar_comando_stm32("CALC_VRMS");
    } else if (params->metodo == "RALSTON") {
        snprintf(buffer, sizeof(buffer), "Y0=%.6f", params->y0);
        enviar_comando_stm32(buffer);
        delay(100);
        snprintf(buffer, sizeof(buffer), "H=%.6f", params->ralston_h);
        enviar_comando_stm32(buffer);
        delay(100);
        snprintf(buffer, sizeof(buffer), "TF=%.6f", params->ralston_tf);
        enviar_comando_stm32(buffer);
        delay(100);
        enviar_comando_stm32("CALC_RK2");
    } else if (params->metodo == "NEWTON") {
        snprintf(buffer, sizeof(buffer), "NPTS=%u", (unsigned)params->newton_points);
        enviar_comando_stm32(buffer);
        delay(100);
        snprintf(buffer, sizeof(buffer), "TQ=%.6f", params->newton_tq);
        enviar_comando_stm32(buffer);
        delay(100);
        enviar_comando_stm32("CALC_NEWTON");
    } else if (params->metodo == "BISECTION") {
        snprintf(buffer, sizeof(buffer), "RA=%.6f", params->bisection_a);
        enviar_comando_stm32(buffer);
        delay(100);
        snprintf(buffer, sizeof(buffer), "RB=%.6f", params->bisection_b);
        enviar_comando_stm32(buffer);
        delay(100);
        enviar_comando_stm32("CALC_BISECTION");
    } else if (params->metodo == "GAUSSJORDAN") {
        String matrixText = params->gauss_matrix;
        int start = 0;
        int row = 0;
        while (row < 6 && start >= 0) {
            int end = matrixText.indexOf('\n', start);
            String rowText = (end >= 0) ? matrixText.substring(start, end) : matrixText.substring(start);
            rowText.trim();
            if (rowText.length() > 0) {
                snprintf(buffer, sizeof(buffer), "GJROW%d=%s", row, rowText.c_str());
                enviar_comando_stm32(buffer);
                delay(100);
                row++;
            }
            if (end < 0) break;
            start = end + 1;
        }
        snprintf(buffer, sizeof(buffer), "GJS=%.6f", params->gauss_scale);
        enviar_comando_stm32(buffer);
        delay(100);
        enviar_comando_stm32("CALC_GJ");
    } else {
        enviar_comando_stm32("CALC_RK2");
    }
    
    // Leer respuesta
    Serial.println("⏳ Esperando resultados...");
    
    int intentos_lectura = 0;
    int intentos_post_resultado = 0;
    bool encontro_resultado = false;
    bool encontro_integral = false;
    ultimo_resultado.integral_v2 = 0.0f;
    
    while (intentos_lectura < 10) {
        uint32_t timeout_linea = 2000;
        if (params->metodo == "SIMPSON" && encontro_resultado && !encontro_integral) {
            // Tras recibir VRMS, esperar poco tiempo por INT para no congelar la UI.
            timeout_linea = 300;
        }

        String linea = leer_linea_stm32(timeout_linea);
        
        if (linea.length() > 0) {
            Serial.print("[STM32→ESP] ");
            Serial.println(linea);
            
            // Buscar resultados según método
            if (params->metodo == "SIMPSON" && linea.indexOf("VRMS=") >= 0) {
                int pos = linea.indexOf("=");
                if (pos >= 0) {
                    String valor_str = linea.substring(pos + 1);
                    ultimo_resultado.vrms = valor_str.toFloat();
                    encontro_resultado = true;
                    ultimo_resultado.valido = true;
                }
            }
            else if (params->metodo == "SIMPSON" && linea.indexOf("INT=") >= 0) {
                int pos = linea.indexOf("=");
                if (pos >= 0) {
                    String valor_str = linea.substring(pos + 1);
                    ultimo_resultado.integral_v2 = valor_str.toFloat();
                    encontro_integral = true;
                }
            }
            else if (params->metodo == "RALSTON" && linea.indexOf("RALSTON=") >= 0) {
                int pos = linea.indexOf("=");
                if (pos >= 0) {
                    String valor_str = linea.substring(pos + 1);
                    ultimo_resultado.vrms = valor_str.toFloat();  // Reutilizar campo para resultado
                    encontro_resultado = true;
                    ultimo_resultado.valido = true;
                }
            }
            else if (params->metodo == "NEWTON" && linea.indexOf("NEWTON=") >= 0) {
                encontro_resultado = true;
                ultimo_resultado.valido = true;
            }
            else if (params->metodo == "BISECTION" && linea.indexOf("BISECTION=") >= 0) {
                int rpos = linea.indexOf("R:");
                if (rpos >= 0) {
                    String valor_str = linea.substring(rpos + 2);
                    int comma = valor_str.indexOf(',');
                    if (comma >= 0) {
                        valor_str = valor_str.substring(0, comma);
                    }
                    ultimo_resultado.vrms = valor_str.toFloat();
                }
                encontro_resultado = true;
                ultimo_resultado.valido = true;
            }
            else if (params->metodo == "GAUSSJORDAN" && linea.indexOf("GJ=") >= 0) {
                encontro_resultado = true;
                ultimo_resultado.valido = true;
            }

            // Condición de salida por método.
            if (params->metodo == "SIMPSON") {
                if (encontro_resultado && encontro_integral) {
                    break;
                }
            } else if (encontro_resultado) {
                break;
            }
        }

        if (params->metodo == "SIMPSON" && encontro_resultado && !encontro_integral) {
            intentos_post_resultado++;
            if (intentos_post_resultado >= 3) {
                // Continuar con VRMS válido aunque no llegue INT.
                break;
            }
        }
        
        intentos_lectura++;
    }
    
    if (encontro_resultado) {
        Serial.println("✓ Resultado recibido correctamente");
        nuevo_resultado = true;
        
        // Guardar en historial
        if (historial.count < 10) {
            historial.vrms_valores[historial.count] = ultimo_resultado.vrms;
            historial.intervalos_valores[historial.count] = 0;
            historial.count++;
        }
    } else {
        Serial.println("✗ Timeout esperando V_RMS");
        ultimo_resultado.valido = false;
    }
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
        <h1>Menu de Metodos Numericos</h1>
        <div class="subtitle">Control web del STM32F411; la salida detallada se muestra en la TFT</div>

        <div class="menu-card">
            <div class="menu-title">Opciones disponibles</div>
            <ul class="menu-list">
                <li>Simpson 1/3 para V_RMS</li>
                <li>Ralston RK2 para el circuito RLC</li>
                <li>Newton para interpolacion de la curva RLC</li>
                <li>Biseccion para resistencia equivalente</li>
                <li>Gauss-Jordan para corrientes de malla</li>
                <li>Vista de resultado o vista de grafica</li>
            </ul>
        </div>
        
        <div class="grid">
            <div class="form-group">
                <label>Metodo Numerico:</label>
                <select id="metodo" onchange="actualizarMetodo()">
                    <option value="SIMPSON" selected>Simpson 1/3</option>
                    <option value="RALSTON">Ralston RK2</option>
                    <option value="NEWTON">Newton Interpolation</option>
                    <option value="BISECTION">Biseccion RLC</option>
                    <option value="GAUSSJORDAN">Gauss-Jordan</option>
                </select>
            </div>

            <div class="form-group">
                <label>Vista en TFT:</label>
                <select id="vista">
                    <option value="RESULT" selected>Resultado</option>
                    <option value="GRAPH">Grafica</option>
                </select>
            </div>

            <div class="form-group" id="amp_group">
                <label>Amplitud A:</label>
                <input type="number" id="amplitud" value="1.0" step="0.1" min="0">
                <small style="color:#999; margin-top:3px;">Solo se usa en Simpson</small>
            </div>

            <div class="form-group" id="ralston_group" style="display:none;">
                <label>Ralston (Y0, H, TF):</label>
                <input type="number" id="y0" value="0.0" step="0.1">
                <input type="number" id="ralston_h" value="0.1" step="0.01" min="0.001" style="margin-top:6px;">
                <input type="number" id="ralston_tf" value="50.0" step="1" min="0.1" style="margin-top:6px;">
            </div>

            <div class="form-group" id="newton_group" style="display:none;">
                <label>Newton (NPTS, TQ):</label>
                <input type="number" id="newton_points" value="20" step="1" min="2" max="100">
                <input type="number" id="newton_tq" value="0.005" step="0.0001" min="0" style="margin-top:6px;">
            </div>

            <div class="form-group" id="bisection_group" style="display:none;">
                <label>Biseccion [RA, RB]:</label>
                <input type="number" id="bisection_a" value="0.0" step="0.1">
                <input type="number" id="bisection_b" value="100.0" step="0.1" style="margin-top:6px;">
            </div>

            <div class="form-group" id="gauss_group" style="display:none;">
                <label>Gauss-Jordan (Escala RHS):</label>
                <input type="number" id="gauss_scale" value="1.0" step="0.1">
                <label style="margin-top:10px;">Matriz aumentada 6x7</label>
                <textarea id="gauss_matrix" rows="8" style="width:100%;padding:10px;border:2px solid #e0e0e0;border-radius:8px;font-family:monospace;font-size:0.85em;line-height:1.4;">10,-1,2,0,0,0,14
-1,11,-1,3,0,0,30
2,-1,10,-1,0,0,26
0,3,-1,8,-2,0,25
0,0,0,-2,6,-1,16
0,0,0,0,-1,5,25</textarea>
                <small style="color:#999; margin-top:3px;">6 filas, 7 valores por fila separados por coma</small>
            </div>
        </div>
        
        <div class="button-group">
            <button class="btn-calcular" onclick="calcular()">Ejecutar</button>
            <button class="btn-limpiar" onclick="limpiar()">Limpiar</button>
        </div>
        
        <div id="estado"></div>
        <div id="resultado"></div>
        
        <div class="info-box">
            <strong>Simpson:</strong> VRMS e integral se muestran en la TFT<br>
            <strong>Ralston:</strong> resultado y grafica RLC se muestran en la TFT<br>
            <strong>Newton:</strong> grafica e interpolacion se muestran en la TFT<br>
            <strong>Biseccion:</strong> resistencia, error e iteraciones se muestran en la TFT<br>
            <strong>Gauss-Jordan:</strong> las 6 corrientes se muestran en la TFT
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
                vista: document.getElementById('vista').value,
                amplitude: parseFloat(document.getElementById('amplitud').value),
                y0: parseFloat(document.getElementById('y0').value),
                ralston_h: parseFloat(document.getElementById('ralston_h').value),
                ralston_tf: parseFloat(document.getElementById('ralston_tf').value),
                newton_points: parseInt(document.getElementById('newton_points').value),
                newton_tq: parseFloat(document.getElementById('newton_tq').value),
                bisection_a: parseFloat(document.getElementById('bisection_a').value),
                bisection_b: parseFloat(document.getElementById('bisection_b').value),
                gauss_scale: parseFloat(document.getElementById('gauss_scale').value),
                gauss_matrix: document.getElementById('gauss_matrix').value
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
                    estado.innerHTML = '<div class="resultado"><h3><span class="status-indicator status-ok"></span>Calculo completado; revisa la TFT</h3></div>';
                    resultado.innerHTML = '<div class="resultado"><h3>La TFT muestra el resultado completo</h3><p>Metodo seleccionado: ' + data.metodo + '</p></div>';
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
            const ralstonGroup = document.getElementById('ralston_group');
            const newtonGroup = document.getElementById('newton_group');
            const bisectionGroup = document.getElementById('bisection_group');
            const gaussGroup = document.getElementById('gauss_group');
            ampGroup.style.display = metodo === 'SIMPSON' ? 'flex' : 'none';
            ralstonGroup.style.display = metodo === 'RALSTON' ? 'flex' : 'none';
            newtonGroup.style.display = metodo === 'NEWTON' ? 'flex' : 'none';
            bisectionGroup.style.display = metodo === 'BISECTION' ? 'flex' : 'none';
            gaussGroup.style.display = metodo === 'GAUSSJORDAN' ? 'flex' : 'none';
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
    
    // Metodo (default SIMPSON)
    if (doc.containsKey("metodo")) {
        params_actual.metodo = doc["metodo"].as<String>();
    } else {
        params_actual.metodo = "SIMPSON";
    }

    // Vista (default RESULT)
    if (doc.containsKey("vista")) {
        params_actual.vista = doc["vista"].as<String>();
    } else {
        params_actual.vista = "RESULT";
    }
    
    // Amplitud para Simpson
    if (doc.containsKey("amplitude")) {
        params_actual.amplitude = doc["amplitude"];
    }

    if (doc.containsKey("y0")) {
        params_actual.y0 = doc["y0"];
    }
    if (doc.containsKey("ralston_h")) {
        params_actual.ralston_h = doc["ralston_h"];
    }
    if (doc.containsKey("ralston_tf")) {
        params_actual.ralston_tf = doc["ralston_tf"];
    }
    if (doc.containsKey("newton_points")) {
        params_actual.newton_points = (uint16_t)doc["newton_points"].as<int>();
    }
    if (doc.containsKey("newton_tq")) {
        params_actual.newton_tq = doc["newton_tq"];
    }
    if (doc.containsKey("bisection_a")) {
        params_actual.bisection_a = doc["bisection_a"];
    }
    if (doc.containsKey("bisection_b")) {
        params_actual.bisection_b = doc["bisection_b"];
    }
    if (doc.containsKey("gauss_scale")) {
        params_actual.gauss_scale = doc["gauss_scale"];
    }
    if (doc.containsKey("gauss_matrix")) {
        params_actual.gauss_matrix = doc["gauss_matrix"].as<String>();
    }
    
    // Enviar parámetros al STM32
    enviar_parametros_vrms(&params_actual);
    
    // Preparar respuesta
    StaticJsonDocument<512> respuesta;
    
    if (ultimo_resultado.valido) {
        respuesta["resultado"] = ultimo_resultado.vrms;
        respuesta["metodo"] = params_actual.metodo;
        respuesta["vista"] = params_actual.vista;
        respuesta["valido"] = true;
        
        // Campos especificos de Simpson
        if (params_actual.metodo == "SIMPSON") {
            respuesta["vrms"] = ultimo_resultado.vrms;
            respuesta["integral_v2"] = ultimo_resultado.integral_v2;
            respuesta["amplitude"] = params_actual.amplitude;
        }
        // Campos especificos de Ralston
        else if (params_actual.metodo == "RALSTON") {
            respuesta["y_final"] = ultimo_resultado.vrms;
        }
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
    json["stm32_conectado"] = nuevo_resultado;
    json["ultimo_vrms"] = ultimo_resultado.vrms;
    json["ultimo_metodo"] = params_actual.metodo;
    json["ultima_vista"] = params_actual.vista;
    json["historial_calculos"] = historial.count;
    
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
