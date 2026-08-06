#IKER EMILIANO GARCÍA BARRERA 05-09-2024

#Ejercicio 1.-

# Valores proporcionados
val <- c(11, 11/30, 110/30, 11, 11/30, 110/30, 8, 4/15, 80/30) # nolint: infix_spaces_linter, infix_spaces_linter, line_length_linter.

#a) La variable es categorica (cualitativa), y su densisad es discreta

#b) Tabla de resumen  # nolint: trailing_whitespace_linter. # nolint: trailing_whitespace_linter, line_length_linter, line_length_linter.
# Crear la matriz
mat <- matrix(val, nrow = 3, byrow = TRUE)

# Darles nombres a las columnas y filas
colnames(mat) <- c("Frecuencia", "F. Relativa", "Porcentaje")
rownames(mat) <- c("Azul", "Verde", "Rojo")

# Imprimir la matriz
print(mat)


# Graficar la grafica de pastel
porcentaje <- mat[, "Porcentaje"]
pie(porcentaje, labels = rownames(mat), col = c("blue", "green", "red"), main = "Colores de lab elegidos", sub = "Iverax México: Resultado de la encuesta elabordapor la empresa") # nolint: line_length_linter.

# Graficar la grafica de barras
frecuencia <- mat[, "Frecuencia"]
barplot(frecuencia, beside = TRUE, col = c("blue","green", "red"), main = "Colores de lab elegidos", xlab = "Colores", ylab = "Frecuencia", names.arg = rownames(mat), sub = "Iverax México: Resultado de la encuesta elabordapor la empresa")




#Ejercicio 2 .-

#Datos que da el ejercicio
dat <- c(17.16, 7.02, 11.10, 8.19, 14.10, 22.00, 10.67, 4.05, 16.45, 10.26, 10.08, 11.16, 15.93, 7.38, 11.96, 15.00, 10.92, 7.22, 10.00, 10.00)

# a) Encontrar la moda, mediana y media

# Media
media <- mean(dat)

# Mediana
mediana <- median(dat)

# Moda
moda <- as.numeric(names(sort(table(dat), decreasing = TRUE))[1])

cat("Moda:", moda, "\n")
cat("Mediana:", mediana, "\n")
cat("Media aritmética:", media, "\n")

# b) Obtenga la desviación estándar y el coeficiente de variación.

# Desviación estándar
desviacion_estandar <- sd(dat)

# Coeficiente de variación
coeficiente_variacion <- (desviacion_estandar / media) * 100

cat("Valor de la Desviación estándar:", desviacion_estandar, "\n")
cat("Valor de la Coeficiente de variación (%):", coeficiente_variacion, "\n")


# c) Grafica de Puntos
stripchart(dat, method = "stack", pch = 19, col = "cyan", main = "Grafica de Puntos de Alturas", xlab = "Altura (m)", sub = "Revista Mexicana de Agroecosistemas")

# d) Diagrama de caja y brazos
boxplot(dat, horizontal = TRUE, col = "coral", main = "Grafica de Caja y Brazos de Alturas", xlab = "Altura (m)", sub = "Revista Mexicana de Agroecosistemas")

# e) Identificar valores atípicos o extraños
valatipicos <- boxplot.stats(dat)$out
cat("Valores atípicos o extraños:", valatipicos, "\n")

# f) Percentil 35
percentil35 <- quantile(dat, 0.35)
cat("Percentil 35:", percentil35, "\n")

# g) Coeficiente de sesgo
coeficientede_sesgo <- (media - moda) / desviacion_estandar
cat("Coeficiente de sesgo:", coeficientede_sesgo, "\n")







# Ejercicio 3.-

# Datos proporcionados
Clases <- c("[19-22.5]", "(22.5-26]", "(26-29.5]", "(29.5-33]", "(33-36.5]", "(36.5-40)")
porcentaje <- c(20/7, 20/7, 100/7, 220/7, 220/7, 120/7)
frec <- c(1, 1, 5, 11, 11, 6)
frec_relativa <- c(1/35, 1/35, 5/35, 11/35, 11/35, 6/35)

# Crear la tabla de frecuencias
tabladefrecuencias <- data.frame(Clases = Clases, Frecuencia = frec, Frec_Relativa = frec_relativa, Porcentaje = porcentaje)

# Mostrar la tabla
print(tabladefrecuencias)

# Paso adicional: Calcular la frecuencia acumulada
Porcentaje <- cumsum(porcentaje)

# Ojiva
plot(c(19, 22.5, 26, 29.5, 33, 36.5, 40), c(0, Porcentaje), type = "o", col = "blue", xlab = "Clases", ylab = "Frecuencia acumulada", main = "Ojiva", pch = 16, sub = "Universidad de Florida")

#b) Histograma de frecuencias relativas
breaks <- c(19, 22.5, 26, 29.5, 33, 36.5, 40)  # Límites de las clases
hist(rep(breaks[-length(breaks)], Porcentaje * 35), breaks = breaks, freq = FALSE, col = "#8447ca",  main = "Histograma de Frecuencias Relativas", xlab = "Clases", ylab = "Frecuencia Relativa", border = "blue", sub = "Universidad de Florida")

# Generar datos representativos para cada clase (usando los puntos medios)
puntos_medios <- (head(breaks, -1) + tail(breaks, -1)) / 2
datos_representativos <- rep(puntos_medios, times = frec)

# Crear el diagrama de caja y brazos
boxplot(datos_representativos, horizontal = TRUE, col = "#97a021", main = "Diagrama de Caja y Brazos", xlab = "Datos Aproximados")

# Identificar posibles valores atípicos
outliers <- boxplot.stats(datos_representativos)$out
cat("Valores atípicos:", outliers, "\n")





#Ejercicio 4.-

#a) Datos de precios de las habitaciones
costos <- c(163, 177, 166, 126, 123, 120, 144, 173, 160, 192, 125, 167, 245, 146, 139, 134, 167, 162, 145, 207)

# Calcular la mediana
mediana <- median(costos)

# Calcular la media
media <- mean(costos)

# Calcular la moda
moda <- as.numeric(names(sort(table(costos), decreasing = TRUE))[1])

# Mostrar los resultados
cat("Mediana:", mediana, "\n")
cat("Media aritmética:", media, "\n")
cat("Moda:", moda, "\n")

# b) Gráfico de tallo y hojas
stem(costos)

# c) Diagrama de caja y brazos
boxplot(costos, horizontal = TRUE, col = "#329e1d", main = "Diagrama de Caja y Brazos de Precios", xlab = "Precio (dólares)", sub = "estudio de caracterización edafológica, en la Revista Mexicana de Agroecosistemas")

# d) Identificar valores atípicos
valores_atipicos <- boxplot.stats(costos)$out

# Mostrar los valores atípicos
cat("Valores atípicos:", valores_atipicos, "\n")



