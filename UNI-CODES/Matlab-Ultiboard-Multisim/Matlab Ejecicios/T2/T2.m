clc; % Limpia la consola
clear all; % Elimina todas las variables

vec=[]; % Crea un vector vaacio para la señal cuadrada
vec2=[]; % Crea un vector vacio para la señal triangular
z=1:1:1024; % Crea un vector llamado `z` con valores desde 1 hasta 1024

for(i=0:1:1023) % Crea un bucle `for` que recorre valores de 0 a 1023. 
    if(i<512) % Es una condición: Si `i` es menor que 512.
        vec=[vec,1]; % Asigna a cada valor de i menor que 512 el valor 1
        vec2(i+1)=1.2*i/512; % Usando la formula de la pendiente asigna valores a vec2 de manera creciente 
    else % Es una condición: Si `i` es  mayor que 512.
        vec=[vec,0]; % Asigna a cada valor de i mayor que 512 el valor 0
        vec2(i+1)= vec2(1024-i); % Usando la formula de la pendiente asigna valores a vec2 de manera decreciente
    end % Termina el if y else
end % Termina el for

i=1:1:1024;

plot(z,vec,'-g'); % Grafica `vec` contra `z` con una línea verde. Esto representa una señal cuadrada.
hold on; % Retiene el plot de arriba para que se vean los 2 graficos juntos

plot(z,vec2,'-m'); % Grafica `vec2` contra `z` con una línea magenta. Representa una señal triangular.

axis([0 1024 0 2]); % Establece los límites de la gráfica en el eje x entre 0 y 1024, y en el eje y entre 0 y 2. 

saveas(gcf, 'Al_Graph.png')