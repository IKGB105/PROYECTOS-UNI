clc; % Limpia la consola

clear all; % Elimina todas las variables

i=1:1:1024; % Crea un vector de 1024 con valores que van de 1 hasta 1024   i=[1, 2, 3, 4, ...., 1024]

vectors = 10*sin(4*pi*i/1024); % Crea un vector que calcula una señal senoidal para cada valor de i con una amplitud de 10 y multiplicando el perido por 2

vectorc = 10*cos(4*pi*i/1024); % Crea un vector que calcula una señal de coseno para cada valor de i con una amplitud de 10

vectort = 5*sawtooth(4*pi*i/1024 ); % Crea un vector que calcula una señal triangular para cada valor de i con una amplitud de 5

rectangular = 5*square(4*pi*i/1024,50); % Crea una señal cuadrada para cada valor de i con 5 de amplitud y 2pi de periodo

v=vectors'; % Es la manera de obtener la transpuesta del vector o matris '

plot(i,vectors,'-r'); % Plot va a graficar la señal senoidal siempre es x (i) contra y (Amplitudes de señal senoidal) y r es el color rojo

hold on; % Sostenemos la grafica (Que se mantenga)

plot(i,vectorc,'.b');% Plot va a graficar la señal de coceno siempre es x (i) contra y (Amplitudes de señal coceno) y b el color blue

axis([0 1024 -10 10]); % Limitamos lo que queremos ver en este caso de 0-1024 en xy de -10 a 10 en y

xlabel('Señales varias (t)'); % Ponemos la etiqueta en la label del eje x

ylabel('Amplitud'); % Ponemos la etiqueta en la label del eje y

grid on ; % Pone la rejilla gris

plot(i,rectangular,'-m'); % Plot va a graficar la señal cuadrada siempre es x (i) contra y (Amplitudes de señal cuadrada) y m es el color magenta

plot(i,vectort,'-g'); % Plot va a graficar la señal triangular siempre es x (i) contra y (Amplitudes de señal triangular) y g es el color verde

saveas(gcf, 'Al_Graph.png')