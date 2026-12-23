#Problema 1
uti = c(-5000, 10000, 30000)
prob = c(0.2, 0.5, 0.3)

# a) Cálculo de la utilidad esperada
utilidad_esperada = sum(uti * prob); utilidad_esperada
#Respuesta 13,000

# b) Función de distribución de probabilidad acumulada y gráfico
fda = cumsum(prob)
plot(uti, fda, type ="l", main = "Función de Distribución Acumulada", xlab = "Utilidades", ylab = "Probabilidad acumulada", sub="Elaboracion Propia 3°A Electronica", col = "#7c471c")

#Momentos
m1=sum(uti*prob); m1
m2=sum((uti^2)*prob);m2
m3=sum((uti^3)*prob);m3
m4=sum((uti^4)*prob);m4

# d) Varianza y desviación estándar
varianza = m2 - m1^2; varianza
#Respuesta 190 250 000

desviacion_estandar = sqrt(varianza);desviacion_estandar
#Respuesta 13,791.31

#####################################################################

#Problema 2
n = 8    # Número de personas
p = 0.95 # Probabilidad de éxito

# a) Probabilidad de que exactamente 6 de 8 personas sean exitosas
prob6 = dbinom(6, size = n, prob = p);prob6
#0.0746

# b) Probabilidad de que al menos 6 personas sean exitosas
probalmenos6 = sum(dbinom(6:8, size = n, prob = p)); probalmenos6
#0.9623

#c) ¿De que ninguna persona que acaban de pasar el test será trabajador exitoso?
probade0 = dbinom(x = 0, size = n, prob = p); probade0
#6.34e-11

#e) Obtener la varianza y su deviación estándar y Factores de forma
Varianza = n*p*((1-p)); Varianza
#0.38

Desviacion = sqrt(Varianza); Desviacion
#0.6164

valor_esperado = n * p; valor_esperado
#7.6

#################################################################

# Problema 3
lambda = 5 # Número promedio de accidentes por año

# a) Probabilidad de que ocurran exactamente 7 accidentes
prob7 = dpois(7, lambda = lambda); prob7
#0.104449

# b) Probabilidad de que no ocurra ningún accidente
prob0 = dpois(0, lambda = lambda); prob0
#0.006737

# c) Probabilidad de que ocurran a lo más 5 accidentes
probmax5 = ppois(5, lambda = lambda); probmax5
#0.61596

# d) Valor esperado y desviación estándar
valor_esperado = lambda; valor_esperado
#5

desviacion_estandar = sqrt(lambda); desviacion_estandar
#2.236068

# e) Probabilidad de que ocurran exactamente 15 accidentes en 5 años
lambda5años = lambda * 5; lambda5años
#25

probl15 = dpois(15, lambda = lambda5años);probl15
#0.00989061

####################################################################

#Problema 4
total_bolas <- 15    # Total de bolas
bolas_rojas <- 10    # Número de bolas rojas
bolas_blancas <- 5   # Número de bolas blancas
bolas_extraidas <- 6 # Número de bolas extraídas

# a) Probabilidad de extraer 2 bolas blancas y 4 rojas
prob2b4r = dhyper(2, bolas_blancas, bolas_rojas, bolas_extraidas); prob2b4r
#0.4195804

# b) Probabilidad de extraer a lo más 2 bolas blancas
probm2b = sum(dhyper(0:2, bolas_blancas, bolas_rojas, bolas_extraidas)); probm2b
# 0.7132867

# c) Valor esperado y desviación estándar de bolas blancas extraídas
media_blancas = bolas_extraidas * (bolas_blancas / total_bolas); media_blancas
# 2

varianza_blancas <- (bolas_extraidas * (bolas_blancas / total_bolas) * (1 - (bolas_blancas / total_bolas)) * ((total_bolas - bolas_extraidas) / (total_bolas - 1))); varianza_blancas
# 0.8571429

desviacion_estandarb <- sqrt(varianza_blancas);desviacion_estandarb
# 0.9258021

# d) Probabilidad de al menos 4 bolas rojas
probalm4r <- sum(dhyper(4:6, bolas_rojas, bolas_blancas, bolas_extraidas));probalm4r
#0.7132867

################################################################3

#Problema 5
p <- 0.3  # Probabilidad de que recite bien en un intento

# a) Probabilidad de que recite sus líneas correctamente por primera vez en la sexta toma
prob1_6 <- dgeom(5, prob = p);prob1_6
#0.050421

# b) Probabilidad de que recite sus líneas correctamente por segunda vez en la novena toma
prob2_9 <- dnbinom(7, size = 2, prob = p);prob2_9
#0.0592951

# c) Número esperado de tomas hasta que recite por tercera vez sus líneas correctamente
esperado_3ra <- 3 / p; esperado_3ra
# 10

#

