#Comandos basicos
x <- c(1:10, 25, 2.1);x
length(x)
objects()
#borrar objetos
rm(x)

#Matrices
?matrix
y = matrix(data = x, nrow = 3, ncol = 4); y
y1 = matrix(data = x, nrow = 6, ncol = 5, byrow = TRUE); y1

#Operaciones artimeticas
#Operaciones elemento por elemento
#+/*-^#
y + y1
dim(y)
dim(y1)

y3 =3*y; y3
dim(y3)

y-y3
y/y3
y*y3
y^y3

#Operaciones matriciales
#Verificar las dimensiones de las matrices

#Transpuesta:
y4 = t(y1);y4

#Multiplicacion:
dim(y)
dim(y3)
y%*%y3
dim(y4)

y5 = t(y3);y3
dim(y5)

y3%*%y5


#Posiciones: 
y5
y5[2,3]
y5[1,]
y5[,2]
y5[3,c(2,3)]


#Eliminar columnas [Renglones, columnas]
y5[-1,]

#Hojas de datos
a = matrix(c(1, 0, 1, 0, 0, 1, 22, 64, 34, 52, 16, 51, 4, 4, 1, 2, 3, 5), nrow=6, ncol=3);a

sum(a)
mean(a)
sd(a)
summary(a)

sum(a[,1])
sum(a[1,])

colSums(a)
colMeans(a)

rowSums(a)
rowMeans(a)

sd(a[,2])
length(a)
length(a[,2])

#Matriz en una hoja de datos
a = as.data.frame(a)
colnames(a) = c("Genero", "Edad", "Profesion")
a

d=read.table(file.choose(), header=TRUE, sep="\t")

#Grafica de Barras
?barplot

barplot(height, width = 1, space = NULL, names.arg = NULL, legend.text = NULL, beside = FALSE, horiz = FALSE, density = NULL, angle = 45, col = NULL, 
    border = par("fg"), main = NULL, sub = NULL, xlab = NULL, ylab = NULL)

attach(a)
names(a)
[1] "Genero"    "Edad"      "Profesion"
Genero
Edad
Profesion
a$Genero
a[,1]
ta=table(Género)
ta

barplot(ta)

barplot(ta, names.arg = c("Femenino","Masculino"), main="Genero del estudiante")
barplot(ta, names.arg = c("Femenino","Masculino"), main="Genero del estudiante", ylab ="Frecuencias", xlab="Genero", sub ="Fuente: Elaboracion propia, 3A, Electronica, UAA")
barplot(ta, names.arg = c("Femenino","Masculino"), main="Genero del estudiante", ylab ="Frecuencias", xlab="Genero", sub ="Fuente: Elaboracion propia, 3A, Electronica, UAA", col = c("seashell", "orange"), border = par("fg"))

colors()
save.image()

