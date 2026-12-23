clc; % Limpia la consola
clear all; % Elimina todas las variables

i=1:1:1024; % Se crea un vector i que va de 1 a 1024 de 1 a 1

seno=10*sin(2*pi*i/1024); % Un vector que hace la formula de seno y la acumula en cada valor

coseno=10*cos(2*pi*i/1024); % Un vector que hace la formula de coseno y la acumula en cada valor

cuadrada=10*square(2*pi*i/1024,50); % Un vector que hace la formula cuadratica y la acumula en cada valor

tri=10*sawtooth(2*pi*i/512,1/2); % Un vector que hace la formula traingular y la acumula en cada valor

dersin=100*diff(seno); % Se crea un vector que deriva el valor de seno 
dercos=100*diff(coseno); % Se crea un vector que deriva el valor de coseno
dercuad=100*diff(cuadrada); % Se crea un vector que deriva el valor la cuadrada 
dertri=100*diff(tri); % Se crea un vector que deriva el valor la triangular

dersin=[dersin,dersin(1023)]; %Se copia el ultimo valor de la funcion al final para hacerla de 1024 valores  
dercos=[dercos,dercos(1023)]; %Se copia el ultimo valor de la funcion al final para hacerla de 1024 valores  
dercuad=[dercuad,dercuad(1023)]; %Se copia el ultimo valor de la funcion al final para hacerla de 1024 valores  
dertri=[dertri,dertri(1023)];  %Se copia el ultimo valor de la funcion al final para hacerla de 1024 valores  

intsin=cumtrapz(seno)/100; % Se crea un vector que integra el valor de seno 
intcos=cumtrapz(coseno)/100; % Se crea un vector que integra el valor de coseno
intcuad=cumtrapz(cuadrada)/100; % Se crea un vector que integra el valor la cuadrada 
inttri=cumtrapz(tri)/100; % Se crea un vector que integra el valor la triangular

figure(1); % Crea la figura 1 para hacer plot
plot(i,seno,'-g'); % Grafica el vector contra `i` 
hold on; % Retiene el plot de arriba para que se vean los 4 graficos juntos
plot(i,coseno,'-b'); % Grafica el vector contra `i`
plot(i,cuadrada,'-r'); % Grafica el vector contra `i`
plot(i,tri,'-m'); % Grafica el vector contra `i`
grid on;  % Activa las rejillas para facilitar la lectura
xlabel('Vector i');  % Etiqueta del eje x
ylabel('Amplitud');  % Etiqueta del eje y
title('Ondas Originales');  % Título de la figura
legend;  % Muestra la leyenda para identificar las líneas
saveas(gcf, 'Al_Graph.png') % Guarda la figura como archivo PNG

figure(2); % Crea la figura 2 para hacer plot
plot(i,dersin,'-g'); % Grafica el vector contra `i` 
hold on; % Retiene el plot de arriba para que se vean los 4 graficos juntos
plot(i,dercos,'-b'); % Grafica el vector contra `i`
plot(i,dercuad,'-r'); % Grafica el vector contra `i`
plot(i,dertri,'-m'); % Grafica el vector contra `i`
grid on;  % Activa las rejillas para facilitar la lectura
xlabel('Vector i');  % Etiqueta del eje x
ylabel('Amplitud');  % Etiqueta del eje y
title('Derivadas de las ondas');  % Título de la figura
legend;  % Muestra la leyenda para identificar las líneas
saveas(gcf, 'Al_Graph2.png') % Guarda la figura como archivo PNG

figure(3); % Crea la figura 3 para hacer plot
plot(i,intsin,'-g'); % Grafica el vector contra `i` 
hold on; % Retiene el plot de arriba para que se vean los 4 graficos juntos
plot(i,intcos,'-b'); % Grafica el vector contra `i`
plot(i,intcuad,'-r'); % Grafica el vector contra `i`
plot(i,inttri,'-m'); % Grafica el vector contra `i`
xlabel('Vector i');  % Etiqueta del eje x
ylabel('Amplitud');  % Etiqueta del eje y
title('Integrales de las ondas');  % Título de la figura
legend;  % Muestra la leyenda para identificar las líneas
saveas(gcf, 'Al_Graph3.png')% Guarda la figura como archivo PNG