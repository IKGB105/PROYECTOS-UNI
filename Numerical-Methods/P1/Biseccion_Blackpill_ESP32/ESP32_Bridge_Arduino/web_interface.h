// web_interface.h - HTML Interface for Dual Mode (Bisection + Gauss-Jordan)

const char WEB_HTML[] PROGMEM = R"rawliteral(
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
            font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', Roboto, sans-serif;
            background: #1a1a1a;
            color: #f5f5f5;
            padding: 20px;
        }
        .container {
            max-width: 1400px;
            margin: 0 auto;
            background: #2d2d2d;
            border-radius: 12px;
            overflow: hidden;
        }
        .header {
            background: #6c757d;
            padding: 20px;
            text-align: center;
            border-bottom: 3px solid #495057;
        }
        .header h1 { font-size: 1.8em; margin-bottom: 5px; }
        .header p { color: #e0e0e0; font-size: 0.95em; }
        .mode-selector {
            display: flex;
            justify-content: center;
            gap: 10px;
            padding: 20px;
            background: #242424;
        }
        .mode-btn {
            padding: 12px 30px;
            border: 2px solid #6c757d;
            background: #2d2d2d;
            color: #9e9e9e;
            border-radius: 8px;
            cursor: pointer;
            font-size: 1em;
            font-weight: 600;
            transition: all 0.3s;
        }
        .mode-btn.active {
            background: #6c757d;
            color: #fff;
            border-color: #495057;
        }
        .mode-btn:hover { background: #3d3d3d; }
        .content { padding: 25px; display: none; }
        .content.active { display: block; }
        .grid-2 {
            display: grid;
            grid-template-columns: 1fr 1fr;
            gap: 20px;
        }
        .card {
            background: #242424;
            padding: 20px;
            border-radius: 8px;
            border: 1px solid #3d3d3d;
        }
        .card h2 {
            color: #9e9e9e;
            margin-bottom: 15px;
            font-size: 1.2em;
            border-bottom: 2px solid #495057;
            padding-bottom: 8px;
        }
        .form-group { margin-bottom: 15px; }
        .form-group label {
            display: block;
            margin-bottom: 5px;
            color: #b0b0b0;
            font-size: 0.9em;
        }
        .form-group input {
            width: 100%;
            padding: 10px;
            background: #1a1a1a;
            border: 1px solid #3d3d3d;
            border-radius: 4px;
            color: #f5f5f5;
            font-size: 0.95em;
        }
        .form-group input:focus {
            outline: none;
            border-color: #6c757d;
        }
        .form-row {
            display: grid;
            grid-template-columns: 1fr 1fr;
            gap: 10px;
        }
        .btn {
            width: 100%;
            padding: 12px;
            background: #495057;
            color: #fff;
            border: none;
            border-radius: 6px;
            font-size: 1em;
            font-weight: 600;
            cursor: pointer;
            transition: all 0.2s;
            margin-top: 10px;
        }
        .btn:hover { background: #5a6268; }
        .btn:disabled {
            background: #3d3d3d;
            color: #6c757d;
            cursor: not-allowed;
        }
        .matrix-input {
            display: grid;
            grid-template-columns: repeat(7, 1fr);
            gap: 5px;
            margin: 15px 0;
        }
        .matrix-input input {
            padding: 8px 4px;
            text-align: center;
            font-size: 0.85em;
        }
        .matrix-label {
            grid-column: 1 / -1;
            text-align: center;
            color: #9e9e9e;
            font-size: 0.85em;
            margin: 10px 0 5px 0;
        }
        .result-box {
            background: #1a1a1a;
            padding: 15px;
            border-radius: 6px;
            border-left: 3px solid #6c757d;
            margin: 10px 0;
        }
        .result-box h3 {
            color: #9e9e9e;
            font-size: 1em;
            margin-bottom: 8px;
        }
        .result-value {
            font-size: 1.6em;
            color: #6c757d;
            font-weight: 600;
        }
        .status {
            padding: 10px;
            border-radius: 4px;
            text-align: center;
            margin: 10px 0;
            font-weight: 500;
        }
        .status-idle { background: #2d2d2d; color: #9e9e9e; }
        .status-working { background: #3d3416; color: #ffc107; }
        .status-success { background: #1e3d1e; color: #4caf50; }
        .status-error { background: #3d1e1e; color: #f44336; }
        #chart-container { height: 350px; margin-top: 15px; }
        .conn-status {
            position: fixed;
            top: 20px;
            right: 20px;
            padding: 8px 16px;
            background: #6c757d;
            border-radius: 6px;
            font-size: 0.85em;
            font-weight: 600;
            z-index: 1000;
        }
        @media (max-width: 1024px) {
            .grid-2 { grid-template-columns: 1fr; }
        }
    </style>
</head>
<body>
    <div class='conn-status' id='connStatus'>Conectando...</div>
    
    <div class='container'>
        <div class='header'>
            <h1>🔬 Métodos Numéricos - STM32 + ESP32</h1>
            <p>Bisección (RLC) + Gauss-Jordan (Mallas)</p>
        </div>
        
        <div class='mode-selector'>
            <button class='mode-btn active' onclick='setMode(1)' id='btn1'>
                📊 Bisección RLC
            </button>
            <button class='mode-btn' onclick='setMode(2)' id='btn2'>
                🔢 Gauss-Jordan 6x6
            </button>
        </div>
        
        <!-- MODO 1: BISECCIÓN -->
        <div class='content active' id='mode1'>
            <div class='grid-2'>
                <div class='card'>
                    <h2>Parámetros del Circuito RLC</h2>
                    <div class='form-group'>
                        <label>Inductancia L (H)</label>
                        <input type='number' id='L' step='any' value='0.001'>
                    </div>
                    <div class='form-group'>
                        <label>Capacitancia C (F)</label>
                        <input type='number' id='C' step='any' value='0.000001'>
                    </div>
                    <div class='form-group'>
                        <label>Relación q/q0</label>
                        <input type='number' id='qq0' step='any' value='0.5'>
                    </div>
                    <div class='form-group'>
                        <label>Tiempo t (s)</label>
                        <input type='number' id='t' step='any' value='0.01'>
                    </div>
                    <div class='form-row'>
                        <div class='form-group'>
                            <label>Intervalo a (Ω)</label>
                            <input type='number' id='a' step='any' value='0'>
                        </div>
                        <div class='form-group'>
                            <label>Intervalo b (Ω)</label>
                            <input type='number' id='b' step='any' value='100'>
                        </div>
                    </div>
                    <div class='form-group'>
                        <label>Cifras significativas n</label>
                        <input type='number' id='cifras' value='4'>
                    </div>
                    <button class='btn' onclick='ejecutarBiseccion()' id='btnBis'>
                        ▶️ CALCULAR RESISTENCIA
                    </button>
                </div>
                
                <div class='card'>
                    <div class='status status-idle' id='statusBis'>
                        Esperando parámetros...
                    </div>
                    <div class='result-box' id='resultBis' style='display:none'>
                        <h3>Resistencia R</h3>
                        <div class='result-value' id='valR'>-- Ω</div>
                        <p style='color:#b0b0b0;margin-top:8px'>
                            Iteraciones: <span id='valIter'>--</span><br>
                            Error εa: <span id='valErr'>--</span>%
                        </p>
                    </div>
                    <div id='chart-container'>
                        <canvas id='chart'></canvas>
                    </div>
                </div>
            </div>
        </div>
        
        <!-- MODO 2: GAUSS-JORDAN -->
        <div class='content' id='mode2'>
            <div class='card'>
                <h2>Sistema de Ecuaciones 6x6</h2>
                <p style='color:#9e9e9e;margin-bottom:15px'>
                    Ingresar matriz de resistencias [R] y vector de voltajes [V]
                </p>
                
                <div class='matrix-label'>Fila 0</div>
                <div class='matrix-input' id='matrix'>
                    <input type='number' step='any' id='m00' placeholder='R00'>
                    <input type='number' step='any' id='m01' placeholder='R01'>
                    <input type='number' step='any' id='m02' placeholder='R02'>
                    <input type='number' step='any' id='m03' placeholder='R03'>
                    <input type='number' step='any' id='m04' placeholder='R04'>
                    <input type='number' step='any' id='m05' placeholder='R05'>
                    <input type='number' step='any' id='v0' placeholder='V0' style='background:#1e3d1e'>
                </div>
                <div class='matrix-label'>Fila 1</div>
                <div class='matrix-input'>
                    <input type='number' step='any' id='m10' placeholder='R10'>
                    <input type='number' step='any' id='m11' placeholder='R11'>
                    <input type='number' step='any' id='m12' placeholder='R12'>
                    <input type='number' step='any' id='m13' placeholder='R13'>
                    <input type='number' step='any' id='m14' placeholder='R14'>
                    <input type='number' step='any' id='m15' placeholder='R15'>
                    <input type='number' step='any' id='v1' placeholder='V1' style='background:#1e3d1e'>
                </div>
                <div class='matrix-label'>Fila 2</div>
                <div class='matrix-input'>
                    <input type='number' step='any' id='m20' placeholder='R20'>
                    <input type='number' step='any' id='m21' placeholder='R21'>
                    <input type='number' step='any' id='m22' placeholder='R22'>
                    <input type='number' step='any' id='m23' placeholder='R23'>
                    <input type='number' step='any' id='m24' placeholder='R24'>
                    <input type='number' step='any' id='m25' placeholder='R25'>
                    <input type='number' step='any' id='v2' placeholder='V2' style='background:#1e3d1e'>
                </div>
                <div class='matrix-label'>Fila 3</div>
                <div class='matrix-input'>
                    <input type='number' step='any' id='m30' placeholder='R30'>
                    <input type='number' step='any' id='m31' placeholder='R31'>
                    <input type='number' step='any' id='m32' placeholder='R32'>
                    <input type='number' step='any' id='m33' placeholder='R33'>
                    <input type='number' step='any' id='m34' placeholder='R34'>
                    <input type='number' step='any' id='m35' placeholder='R35'>
                    <input type='number' step='any' id='v3' placeholder='V3' style='background:#1e3d1e'>
                </div>
                <div class='matrix-label'>Fila 4</div>
                <div class='matrix-input'>
                    <input type='number' step='any' id='m40' placeholder='R40'>
                    <input type='number' step='any' id='m41' placeholder='R41'>
                    <input type='number' step='any' id='m42' placeholder='R42'>
                    <input type='number' step='any' id='m43' placeholder='R43'>
                    <input type='number' step='any' id='m44' placeholder='R44'>
                    <input type='number' step='any' id='m45' placeholder='R45'>
                    <input type='number' step='any' id='v4' placeholder='V4' style='background:#1e3d1e'>
                </div>
                <div class='matrix-label'>Fila 5</div>
                <div class='matrix-input'>
                    <input type='number' step='any' id='m50' placeholder='R50'>
                    <input type='number' step='any' id='m51' placeholder='R51'>
                    <input type='number' step='any' id='m52' placeholder='R52'>
                    <input type='number' step='any' id='m53' placeholder='R53'>
                    <input type='number' step='any' id='m54' placeholder='R54'>
                    <input type='number' step='any' id='m55' placeholder='R55'>
                    <input type='number' step='any' id='v5' placeholder='V5' style='background:#1e3d1e'>
                </div>
                
                <div style='display:flex;gap:10px;margin-top:20px'>
                    <button class='btn' onclick='cargarEjemplo()' style='flex:1;background:#3d3d3d'>
                        📝 Cargar Ejemplo
                    </button>
                    <button class='btn' onclick='limpiarMatriz()' style='flex:1;background:#3d3d3d'>
                        🗑️ Limpiar
                    </button>
                    <button class='btn' onclick='ejecutarGaussJordan()' style='flex:2' id='btnGJ'>
                        ▶️ RESOLVER SISTEMA
                    </button>
                </div>
                
                <div class='status status-idle' id='statusGJ' style='margin-top:20px'>
                    Esperando matriz...
                </div>
                
                <div class='result-box' id='resultGJ' style='display:none;margin-top:15px'>
                    <h3>Corrientes de Malla</h3>
                    <div style='display:grid;grid-template-columns:1fr 1fr 1fr;gap:10px;margin-top:10px'>
                        <div>I1 = <span id='i1' style='color:#6c757d;font-weight:600'>--</span> A</div>
                        <div>I2 = <span id='i2' style='color:#6c757d;font-weight:600'>--</span> A</div>
                        <div>I3 = <span id='i3' style='color:#6c757d;font-weight:600'>--</span> A</div>
                        <div>I4 = <span id='i4' style='color:#6c757d;font-weight:600'>--</span> A</div>
                        <div>I5 = <span id='i5' style='color:#6c757d;font-weight:600'>--</span> A</div>
                        <div>I6 = <span id='i6' style='color:#6c757d;font-weight:600'>--</span> A</div>
                    </div>
                </div>
            </div>
        </div>
    </div>
    
    <script>
        let ws;
        let chart;
        let chartData = [];
        
        // Conectar WebSocket
        function connectWebSocket() {
            ws = new WebSocket('ws://' + window.location.hostname + ':81');
            ws.onopen = () => {
                document.getElementById('connStatus').textContent = '🟢 Conectado';
                document.getElementById('connStatus').style.background = '#1e3d1e';
            };
            ws.onclose = () => {
                document.getElementById('connStatus').textContent = '🔴 Desconectado';
                document.getElementById('connStatus').style.background = '#3d1e1e';
                setTimeout(connectWebSocket, 3000);
            };
            ws.onmessage = (e) => handleMessage(e.data);
        }
        
        // Inicializar gráfica
        function initChart() {
            const ctx = document.getElementById('chart').getContext('2d');
            chart = new Chart(ctx, {
                type: 'line',
                data: {
                    datasets: [{
                        label: 'R (Ω)',
                        data: chartData,
                        borderColor: '#6c757d',
                        backgroundColor: 'rgba(108, 117, 125, 0.1)',
                        tension: 0.3,
                        borderWidth: 2,
                        pointRadius: 3
                    }]
                },
                options: {
                    responsive: true,
                    maintainAspectRatio: false,
                    scales: {
                        x: {
                            type: 'linear',
                            title: { display: true, text: 'Iteración', color: '#9e9e9e' },
                            ticks: { color: '#9e9e9e' },
                            grid: { color: '#3d3d3d' }
                        },
                        y: {
                            title: { display: true, text: 'R (Ω)', color: '#9e9e9e' },
                            ticks: { color: '#9e9e9e' },
                            grid: { color: '#3d3d3d' }
                        }
                    },
                    plugins: {
                        legend: { labels: { color: '#9e9e9e' } }
                    }
                }
            });
        }
        
        // Cambiar modo
        function setMode(modo) {
            document.getElementById('btn1').classList.toggle('active', modo === 1);
            document.getElementById('btn2').classList.toggle('active', modo === 2);
            document.getElementById('mode1').classList.toggle('active', modo === 1);
            document.getElementById('mode2').classList.toggle('active', modo === 2);
            
            // Enviar comando de modo al STM32
            if(ws && ws.readyState === WebSocket.OPEN) {
                ws.send(JSON.stringify({cmd: 'MODO', valor: modo}));
            }
        }
        
        // Ejecutar Bisección
        function ejecutarBiseccion() {
            const datos = {
                cmd: 'BISECCION',
                L: parseFloat(document.getElementById('L').value),
                C: parseFloat(document.getElementById('C').value),
                qq0: parseFloat(document.getElementById('qq0').value),
                t: parseFloat(document.getElementById('t').value),
                a: parseFloat(document.getElementById('a').value),
                b: parseFloat(document.getElementById('b').value),
                cifras: parseInt(document.getElementById('cifras').value)
            };
            
            chartData = [];
            if(chart) chart.update();
            document.getElementById('statusBis').textContent = 'Calculando...';
            document.getElementById('statusBis').className = 'status status-working';
            document.getElementById('resultBis').style.display = 'none';
            document.getElementById('btnBis').disabled = true;
            
            if(ws && ws.readyState === WebSocket.OPEN) {
                ws.send(JSON.stringify(datos));
            }
        }
        
        // Ejecutar Gauss-Jordan
        function ejecutarGaussJordan() {
            const matriz = [];
            for(let i = 0; i < 6; i++) {
                const fila = [];
                for(let j = 0; j < 6; j++) {
                    fila.push(parseFloat(document.getElementById('m'+i+j).value) || 0);
                }
                fila.push(parseFloat(document.getElementById('v'+i).value) || 0);
                matriz.push(fila);
            }
            
            const datos = {
                cmd: 'GAUSS_JORDAN',
                matriz: matriz
            };
            
            document.getElementById('statusGJ').textContent = 'Resolviendo sistema...';
            document.getElementById('statusGJ').className = 'status status-working';
            document.getElementById('resultGJ').style.display = 'none';
            document.getElementById('btnGJ').disabled = true;
            
            if(ws && ws.readyState === WebSocket.OPEN) {
                ws.send(JSON.stringify(datos));
            }
        }
        
        // Cargar ejemplo
        function cargarEjemplo() {
            const ejemplo = [
                [10, -2, 0, 0, 0, 0, 12],
                [-2, 10, -2, 0, 0, 0, 8],
                [0, -2, 10, -2, 0, 0, 6],
                [0, 0, -2, 10, -2, 0, 4],
                [0, 0, 0, -2, 10, -2, 2],
                [0, 0, 0, 0, -2, 10, 1]
            ];
            
            for(let i = 0; i < 6; i++) {
                for(let j = 0; j < 6; j++) {
                    document.getElementById('m'+i+j).value = ejemplo[i][j];
                }
                document.getElementById('v'+i).value = ejemplo[i][6];
            }
        }
        
        // Limpiar matriz
        function limpiarMatriz() {
            for(let i = 0; i < 6; i++) {
                for(let j = 0; j < 6; j++) {
                    document.getElementById('m'+i+j).value = '';
                }
                document.getElementById('v'+i).value = '';
            }
        }
        
        // Manejar mensajes WebSocket
        function handleMessage(data) {
            try {
                const msg = JSON.parse(data);
                
                if(msg.type === 'iteration') {
                    chartData.push({x: msg.iter, y: msg.R});
                    if(chart) chart.update('none');
                }
                else if(msg.type === 'result_biseccion') {
                    document.getElementById('statusBis').textContent = '✓ Cálculo completado';
                    document.getElementById('statusBis').className = 'status status-success';
                    document.getElementById('valR').textContent = msg.R.toFixed(6) + ' Ω';
                    document.getElementById('valIter').textContent = msg.iter;
                    document.getElementById('valErr').textContent = msg.error.toFixed(6);
                    document.getElementById('resultBis').style.display = 'block';
                    document.getElementById('btnBis').disabled = false;
                }
                else if(msg.type === 'result_gauss') {
                    document.getElementById('statusGJ').textContent = '✓ Sistema resuelto';
                    document.getElementById('statusGJ').className = 'status status-success';
                    for(let i = 0; i < 6; i++) {
                        document.getElementById('i'+(i+1)).textContent = msg.corrientes[i].toFixed(6);
                    }
                    document.getElementById('resultGJ').style.display = 'block';
                    document.getElementById('btnGJ').disabled = false;
                }
                else if(msg.type === 'error') {
                    document.getElementById('statusBis').textContent = '✗ ' + msg.msg;
                    document.getElementById('statusBis').className = 'status status-error';
                    document.getElementById('statusGJ').textContent = '✗ ' + msg.msg;
                    document.getElementById('statusGJ').className = 'status status-error';
                    document.getElementById('btnBis').disabled = false;
                    document.getElementById('btnGJ').disabled = false;
                }
            } catch(e) {
                console.log('Parse error:', e);
            }
        }
        
        // Inicializar
        window.onload = () => {
            initChart();
            connectWebSocket();
        };
    </script>
</body>
</html>
)rawliteral";
