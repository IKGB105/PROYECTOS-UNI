# Iker Emiliano García Barrera 22/10/24
rm(list = c(objects())) #-- Remove All
library(RcmdrMisc)

# Definir parámetros
n <- 12

# Probar para diferentes valores de p
valores_p <- c(0.1, 0.5, 0.85)

# Iterar sobre cada valor de p
for (p in valores_p) {
    # Definir X y calcular las probabilidades binomiales
    X <- 0:(n * 2)
    px <- dbinom(x = X, size = n, prob = p)

    # Momentos
    m1 <- sum(X * px) # Media
    m2 <- sum(X^2 * px) # Segundo momento

    # Momentos centrales
    M1 <- sum((X - m1) * px) # Verificación (debe ser 0)
    M2 <- sum((X - m1)^2 * px) # Varianza
    M3 <- sum((X - m1)^3 * px) # Tercer momento central (simetría)
    M4 <- sum((X - m1)^4 * px) # Cuarto momento central (curtosis)

    # Factores de forma
    alfa3 <- M3 / (M2^(3 / 2)) # Coeficiente de simetría
    alfa4 <- M4 / (M2^2) # Coeficiente de curtosis

    # Imprimir resultados
    cat("Resultados para p =", p, "\n")
    cat("Media (m1):", m1, "\n")
    cat("Varianza (M2):", M2, "\n")
    cat("simetría (alfa3):", alfa3, "\n")
    cat("Curtosis (alfa4):", alfa4, "\n\n")

    # Gráfica de barras
    barplot(px, names.arg = X, main = paste("Distribución de probabilidad de X para p =", p), ylab = "p(x)", xlab = "X", col = rainbow(length(px)), border = par("fg"), sub="Fuente: Elaboración própia, 3A, Electrónica, UAA")

    # Función de distribución acumulada
    fx <- cumsum(px)
    plotDistr(x = X, p = fx, discrete = TRUE, cdf = TRUE, main = paste("Distribución acumulada para p =", p), ylab = "F(x)", xlab = "X", sub="Fuente: Elaboración própia, 3A, Electrónica, UAA")

    # Generar tabla de resultados
    tr <- cbind(X, px, fx)
    print(tr)

    # Calcular probabilidades específicas
    px6 <- dbinom(x = 6, size = n, prob = p)
    px2 <- sum(dbinom(x = 0:2, size = n, prob = p))
    px8 <- sum(dbinom(x = 8:n, size = n, prob = p))

    cat("P(X = 6) para p =", p, ":", px6, "\n")
    cat("P(X ≤ 2) para p =", p, ":", px2, "\n")
    cat("P(X ≥ 8) para p =", p, ":", px8, "\n\n")

    # Calcular cuartiles
    q1 <- qbinom(p = 0.25, size = n, prob = p, lower.tail = TRUE)
    cat("Primer cuartil para p =", p, ":", q1, "\n\n")

    # Generar los 1000 números aleatorios binomiales
    b <- rbinom(n = 1000, size = n, prob = p)
    cat("Ejemplos de números aleatorios para p =", p, ":", head(b), "\n\n")
}

####################################################################################################################
####################################################################################################################
####################################################################################################################

rm(list = c(objects())) #-- Remove All
library(RcmdrMisc)

valores_lambda <- c(0.3, 15, 50)
X <- 0:25

for (lambda in valores_lambda) {
    # Calcular las probabilidades de la distribución de Poisson
    px <- dpois(x = X, lambda = lambda)

    # Momentos
    m1 <- sum(X * px) # Media
    m2 <- sum(X^2 * px) # Segundo momento

    # Momentos centrales
    M1 <- sum((X - m1) * px) # Verificación (debe ser 0)
    M2 <- sum((X - m1)^2 * px) # Varianza
    M3 <- sum((X - m1)^3 * px) # Tercer momento central (simetría)
    M4 <- sum((X - m1)^4 * px) # Cuarto momento central (curtosis)

    # Factores de forma
    alfa3 <- M3 / (M2^(3 / 2)) # Coeficiente de simetría
    alfa4 <- M4 / (M2^2) # Coeficiente de curtosis

    # Imprimir resultados
    cat("Resultados para lambda =", lambda, "\n")
    cat("Media (m1):", m1, "\n")
    cat("Varianza (M2):", M2, "\n")
    cat("simetría (alfa3):", alfa3, "\n")
    cat("Curtosis (alfa4):", alfa4, "\n\n")

    # Gráfica de barras de la distribución
    barplot(px, names.arg = X, main = paste("Distribución Poisson(", lambda, ")", sep = ""), ylab = "p(x)", xlab = "X", col = rainbow(length(px)), border = par("fg"), sub="Fuente: Elaboración própia, 3A, Electrónica, UAA")

    # Función de distribución acumulada
    fx <- ppois(q = X, lambda = lambda, lower.tail = TRUE)
    plotDistr(x = X, p = fx, discrete = TRUE, cdf = TRUE, main = paste("Distribución acumulada para lambda =", lambda), ylab = "F(x)", xlab = "X", sub="Fuente: Elaboración própia, 3A, Electrónica, UAA")

    # Generar tabla de resultados
    tr <- cbind(X, px, fx)
    print(tr)

    # Calcular probabilidades específicas
    px5 <- dpois(x = 5, lambda = lambda)
    px2 <- sum(dpois(x = 0:2, lambda = lambda))
    px10 <- sum(dpois(x = 10:50, lambda = lambda))

    cat("P(X = 5) para lambda =", lambda, ":", px5, "\n")
    cat("P(X ≤ 2) para lambda =", lambda, ":", px2, "\n")
    cat("P(X ≥ 10) para lambda =", lambda, ":", px10, "\n\n")

    # Generar números aleatorios Poisson
    b <- rpois(n = 1000, lambda = lambda)
    cat("Ejemplos de números aleatorios para lambda =", lambda, ":", head(b), "\n\n")

    # Tabla de frecuencias de números aleatorios generados
    ta <- table(b)
    barplot(ta, main = paste("Frecuencia de valores generados para lambda =", lambda), ylab = "Frecuencia", xlab = "Valores", sub="Fuente: Elaboración própia, 3A, Electrónica, UAA")
}

####################################################################################################################
####################################################################################################################
####################################################################################################################

rm(list = c(objects())) #-- Remove All
library(RcmdrMisc)

X <- 1:5
Y <- X - 1 # Ajuste para la distribución geométrica (número de fracasos antes del primer éxito)

valores_p <- c(0.1, 0.5, 0.9)

# Iterar sobre cada valor de p
for (p in valores_p) {
    px <- dgeom(x = Y, prob = p)

    # Momentos
    m1 <- sum(X * px) # Media
    m2 <- sum(X^2 * px) # Segundo momento

    # Momentos centrales
    M1 <- sum((X - m1) * px) # Verificación (debe ser 0)
    M2 <- sum((X - m1)^2 * px) # Varianza
    M3 <- sum((X - m1)^3 * px) # Tercer momento central (simetría)
    M4 <- sum((X - m1)^4 * px) # Cuarto momento central (curtosis)

    # Factores de forma
    alfa3 <- M3 / (M2^(3 / 2)) # Coeficiente de simetría
    alfa4 <- M4 / (M2^2) # Coeficiente de curtosis

    # Imprimir resultados
    cat("Resultados para p =", p, "\n")
    cat("Media (m1):", m1, "\n")
    cat("Varianza (M2):", M2, "\n")
    cat("simetría (alfa3):", alfa3, "\n")
    cat("Curtosis (alfa4):", alfa4, "\n\n")

    # Gráfica de barras de la distribución
    barplot(px, names.arg = X, main = paste("Distribución Geométrica(", p, ")", sep = ""), ylab = "p(x)", xlab = "X", sub="Fuente: Elaboración própia, 3A, Electrónica, UAA", col = rainbow(length(px)), border = par("fg"))

    # Función de distribución acumulada
    fx <- pgeom(q = Y, prob = p, lower.tail = TRUE)
    plotDistr(x = X, p = fx, discrete = TRUE, cdf = TRUE, main = paste("Distribución acumulada para p =", p), ylab = "F(x)", xlab = "X", sub="Fuente: Elaboración própia, 3A, Electrónica, UAA")

    # Generar tabla de resultados
    tr <- cbind(X, px, fx)
    print(tr)

    # Calcular probabilidades específicas
    px3 <- dgeom(x = 2, prob = p) # Probabilidad de tener el primer éxito en el 3er intento
    px2 <- sum(dgeom(x = 0:1, prob = p)) # Probabilidad de tener el primer éxito en los primeros dos intentos
    px4plus <- sum(dgeom(x = 3:4, prob = p)) # Probabilidad de tener el primer éxito a partir del cuarto intento

    cat("P(X = 3) para p =", p, ":", px3, "\n")
    cat("P(X ≤ 2) para p =", p, ":", px2, "\n")
    cat("P(X ≥ 4) para p =", p, ":", px4plus, "\n\n")

    # Generar números aleatorios geométricos
    b <- rgeom(n = 200, prob = p) + 1 # +1 para ajustar al formato de 'X'
    cat("Ejemplos de números aleatorios para p =", p, ":", head(b), "\n\n")

    # Tabla de frecuencias de números aleatorios generados
    ta <- table(b)
    barplot(ta, main = paste("Frecuencia de valores generados para p =", p), ylab = "Frecuencia", xlab = "Valores")
}

####################################################################################################################
####################################################################################################################
####################################################################################################################

rm(list = c(objects())) #-- Remove All
library(RcmdrMisc)

# Parámetros de la distribución binomial negativa
r <- 2 # Número de éxitos requeridos
X <- r:5 # Valores posibles para la variable aleatoria
Y <- X - r # Número de fracasos antes de alcanzar 'r' éxitos

# Probabilidades de éxito para iterar
valores_p <- c(0.1, 0.5, 0.9)

for (p in valores_p) {
    px <- dnbinom(x = Y, size = r, prob = p)

    # Momentos
    m1 <- sum(X * px) # Media
    m2 <- sum(X^2 * px) # Segundo momento

    # Momentos centrales
    M1 <- sum((X - m1) * px) # Verificación (debe ser 0)
    M2 <- sum((X - m1)^2 * px) # Varianza
    M3 <- sum((X - m1)^3 * px) # Tercer momento central (simetría)
    M4 <- sum((X - m1)^4 * px) # Cuarto momento central (curtosis)

    # Factores de forma
    alfa3 <- M3 / (M2^(3 / 2)) # Coeficiente de simetría
    alfa4 <- M4 / (M2^2) # Coeficiente de curtosis

    # Imprimir resultados
    cat("Resultados para p =", p, "\n")
    cat("Media (m1):", m1, "\n")
    cat("Varianza (M2):", M2, "\n")
    cat("simetría (alfa3):", alfa3, "\n")
    cat("Curtosis (alfa4):", alfa4, "\n\n")

    # Gráfica de barras de la distribución
    barplot(px, names.arg = X, main = paste("Distribución Binomial Negativa(", p, ")", sep = ""), ylab = "p(x)", xlab = "X", col = rainbow(length(px)), border = par("fg"),  sub="Fuente: Elaboración própia, 3A, Electrónica, UAA")

    # Función de distribución acumulada
    fx <- pnbinom(q = Y, size = r, prob = p, lower.tail = TRUE)
    plotDistr( x = X, p = fx, discrete = TRUE, cdf = TRUE, main = paste("Distribución acumulada para p =", p), ylab = "F(x)", xlab = "X",  sub="Fuente: Elaboración própia, 3A, Electrónica, UAA")

    # Generar tabla de resultados
    tr <- cbind(X, px, fx)
    print(tr)

    # Calcular probabilidades específicas
    px3 <- dnbinom(x = 1, size = r, prob = p) # Probabilidad de tener 1 fracaso antes de 2 éxitos
    px2 <- sum(dnbinom(x = 0:1, size = r, prob = p)) # Probabilidad de tener hasta 1 fracaso antes de 2 éxitos
    px4plus <- sum(dnbinom(x = 3:5, size = r, prob = p)) # Probabilidad de tener 3 o más fracasos antes de 2 éxitos

    cat("P(Y = 1) para p =", p, ":", px3, "\n")
    cat("P(Y ≤ 1) para p =", p, ":", px2, "\n")
    cat("P(Y ≥ 3) para p =", p, ":", px4plus, "\n\n")

    # Generar números aleatorios binomiales negativos
    b <- rnbinom(n = 200, size = r, prob = p) + r # Ajustar al formato de 'X'
    cat("Ejemplos de números aleatorios para p =", p, ":", head(b), "\n\n")

    # Tabla de frecuencias de números aleatorios generados
    ta <- table(b)
    barplot(ta, main = paste("Frecuencia de valores generados para p =", p), ylab = "Frecuencia", xlab = "Valores",  sub="Fuente: Elaboración própia, 3A, Electrónica, UAA")
}
