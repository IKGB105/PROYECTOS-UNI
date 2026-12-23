# Filtro Fir

## ¿Qué es un filtro ?
Un filtro toma una señal de entrada x[n] (una muestra por cada instante de tiempo n) y produce una señal de salida y[n], típicamente para modificar el contenido de frecuencias de la señal: dejar pasar algunas frecuencias, atenuar otras.

![Ejemplos de Filtros](image.png)

## Filtro FIR
Para caracterizar completamente un filtro lineal, alcanza con saber qué hace con un único impulso: una señal que vale 1 en n=0 y 0 en todos los demás instantes. La salida que produce el filtro ante ese impulso se llama respuesta al impulso, y se denota h[n].

* FIR (Finite Impulse Response): h[n] tiene un número finito de valores distintos de cero (por eso tu filtro tiene "N taps" — N valores de h[k], y fuera de ese rango, h[k]=0).

* IIR (Infinite Impulse Response): h[n] nunca se hace exactamente cero, se extiende infinitamente (típicamente con lazos de realimentación). No es tu caso — tu arquitectura no tiene feedback, solo shift register hacia adelante, así que es inherentemente FIR.

![Filtro FIR](image-1.png)

## Convolucion:

EL FIR es una convolucion:
y[n] = Σ h[k] · x[n-k]     (suma sobre k = 0 hasta N-1)

Gracias al teorema de convolucion: Si se convolucionan dos señales, el espectro de la señal resultante es el producto de los espectros de las señales originales. 

Por lo tanto, si se conoce la respuesta al impulso h[n] del filtro, se puede calcular su efecto sobre cualquier señal x[n] mediante la convolución.

Y(f) = H(f) · X(f)

Esto significa: en cada frecuencia f, la amplitud de la salida es la amplitud de la entrada multiplicada por H(f). Si H(f) ≈ 1 en 1 kHz, esa componente pasa casi intacta. Si H(f) ≈ 0 en 12 kHz, esa componente se aplasta a casi nada. Diseñar un filtro FIR es, en el fondo, elegir los valores de h[k] (en el tiempo) para que su transformada H(f) (en frecuencia) tenga la forma que querés — alta cerca de 0, baja después del corte, para un pasa-bajas.

![Convolucion](image-3.png)

## Filtro ideal

Si pudieras elegir H(f) libremente, para un pasa-bajas "perfecto" (rectangular: vale exactamente 1 hasta la frecuencia de corte, y exactamente 0 después), la respuesta al impulso correspondiente (aplicando la transformada de Fourier inversa a ese rectángulo) resulta ser una función sinc:

h_ideal[n] = sin(2π·fc·n) / (π·n)      

El problema: esta sinc es infinita — se extiende hacia n = -∞ y n = +∞, decayendo lentamente. Un filtro FIR real necesita h[n] con soporte finito (por eso "FIR", y por eso tu shift register tiene un tamaño fijo de 17). No podés implementar el filtro ideal exacto con hardware finito.

![Filtro Deseado](image-2.png)

## Windowing

La solución del método de ventaneo es simple, aunque no perfecta: cortás la sinc infinita, quedándote solo con N muestras centradas alrededor de n=0, y descartás el resto. 

Pero cortar bruscamente (equivalente a multiplicar por una "ventana rectangular": 1 adentro del rango, 0 afuera) introduce un artefacto llamado fenómeno de Gibbs: oscilaciones no deseadas cerca del borde de la banda de corte, porque en el dominio de frecuencia, truncar bruscamente en el tiempo se traduce en "manchar" el espectro (los bordes duros generan componentes espurias de alta frecuencia, por así decirlo).

La ventana Hamming (y otras como Hann, Blackman) es una función suave que vale 1 en el centro y decae gradualmente hacia los bordes, en vez de cortar de golpe:

$h[n] = h_ideal[n] · w[n]$

donde w[n] es la ventana. Multiplicar por esta función suave, en vez de la rectangular, reduce mucho las oscilaciones de Gibbs (menor "ripple" en la banda de paso y mejor atenuación en la banda eliminada), a cambio de una transición un poco menos abrupta entre "pasa" y "no pasa" (el corte se vuelve más gradual, no instantáneo). 

![Ventana de blackman](image-4.png)

Es un tradeoff clásico de DSP: cuanto más suave la ventana, menos ripple pero transición más ancha; cuanto más abrupta, transición más angosta pero más ripple. 

![Tipos de ventanas](image-5.png)

Hamming es un punto intermedio muy usado porque da buena atenuación en la banda eliminada sin ensanchar demasiado la transición.

![Tipos de ventanas 2](image-6.png)

## Resumen

1. Calculás h_ideal[n] (la sinc, para tu frecuencia de corte y frecuencia de muestreo) en N puntos, centrada.

2. Calculás w[n], los N valores de la ventana Hamming.

3. Multiplicás punto a punto: h[n] = h_ideal[n] · w[n].

4. Eso te da tus N coeficientes flotantes — los que después convertís a Q1.15, como ya vimos.