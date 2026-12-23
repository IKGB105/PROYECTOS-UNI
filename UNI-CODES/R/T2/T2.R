rm(list = c(objects())) #-- Remove All

#d=read.table(file.choose(), header=TRUE, sep="\t")
#d
#attach(d)
#names(d)
n = 10 
p = 0.5
X = 0:10
px = dbinom(x = X, size = n, prob = p)

#nombre de las variables
#"X"  "px"

#Momentos

m1=X*px
m1=sum(X*px)
m1

m2=X^2*px
m2=sum(X^2*px)
m2

#Momentos centrales
M1=sum((X-m1)*px)
M1

M2=sum((X-m1)^2*px)
M2

M3=sum((X-m1)^3*px)
M3

M4=sum((X-m1)^4*px)
M4


#Factores de forma

#Coeficiente de sesgo
alfa3=M3/(M2^(3/2))
alfa3
#Asimpetrica negativa

#Curtosis
alfa4=M4/(M2^2)
alfa4
#leptocúrica

#Grafica de barras
#Gráfica de barras
#help(barplot)
#?barplot
#barplot(height, width = 1, space = NULL, names.arg = NULL, legend.text = NULL, beside = FALSE,horiz = FALSE, density = NULL, angle = 45,col = NULL, border = par("fg"),main = NULL, sub = NULL, xlab = NULL, ylab = NULL,

#Tabla de frecuencias
#ta=table(Género)
#ta=d$px;ta
ta=px;ta
barplot(ta, names.arg =X)
barplot(ta, names.arg =X,main="Distribución de probabilidad de X",ylab="p(x)",xlab="X", sub="Fuente: Elaboración própia, 3A, Electrónica, UAA")
barplot(ta, names.arg =X,main="Distribución de probabilidad de X",ylab="p(x)",xlab="X", sub="Fuente: Elaboración própia, 3A, Electrónica, UAA", col=rainbow(n=length(px)),border = par("fg")) 

#Función de distribución acumulada
library(RcmdrMisc)
fx=cumsum(px);fx
x=X
#x=1:5
plotDistr(x=x, p=fx, discrete=T, cdf=T)
plotDistr(x=x, p=fx, discrete=T, cdf=T,main="Distribución acumulada", ylab="F(x)",xlab="X", sub="Fuente: Elaboración própia, 3A, Electrónica, UAA")

F = ecdf(fx)
F
plot(F, las=1, main='')

#Tabla de resultados
tr=cbind(X,px,fx)
tr
px6 = dbinom(x = 6, size = n, prob = p); px6
px2 = sum(dbinom(x=0:2, size = n, prob = p)); px2
px8 = sum(dbinom(x=8:n, size = n, prob = p)); px8

#Distribucion Acumulada
pbinom(q=x, size=n, prob=p, lower.tail = TRUE)

#Cuartiles
qbinom(p=0.25, size=n, prob=p, lower.tail = TRUE)

#Aleatorios
b=rbinom(n=200, size=n, prob=p)


############################################
#Distribucion Poisson

#Parametros
lambda = 2 
X = 0:15

#?Poisson
px=dpois(x=X, lambda);px

#Momentos

m1=X*px
m1=sum(X*px)
m1

m2=X^2*px
m2=sum(X^2*px)
m2

#Momentos centrales
M1=sum((X-m1)*px)
M1

M2=sum((X-m1)^2*px)
M2

M3=sum((X-m1)^3*px)
M3

M4=sum((X-m1)^4*px)
M4

#Factores de forma

#Coeficiente de sesgo
alfa3=M3/(M2^(3/2))
alfa3
#Asimpetrica negativa

#Curtosis
alfa4=M4/(M2^2)
alfa4
#leptocúrica

#Tabla de frecuencias
#ta=table(Género)
#ta=d$px;ta
ta=px;ta
barplot(ta, names.arg =X)
barplot(ta, names.arg =X,main="Distribución Poisson(2)",ylab="p(x)",xlab="X", sub="Fuente: Elaboración própia, 3A, Electrónica, UAA")
barplot(ta, names.arg =X,main="Distribución Poisson(2)",ylab="p(x)",xlab="X", sub="Fuente: Elaboración própia, 3A, Electrónica, UAA", col=rainbow(n=length(px)),border = par("fg")) 

#Función de distribución acumulada
library(RcmdrMisc)
fx=ppois(q=X, lambda=lambda, lower.tail=T);fx

#x=1:5 #Grafica de escalera
plotDistr(x=X, p=fx, discrete=T, cdf=T)
plotDistr(x=X, p=fx, discrete=T, cdf=T,main="Distribución acumulada", ylab="F(x)",xlab="X", sub="Fuente: Elaboración própia, 3A, Electrónica, UAA")

F = ecdf(fx)
F
plot(F, las=1, main='')

#Tabla de resultados
tr=cbind(X,px,fx)
tr
px=dpois(x=X, lambda);px
px6 = dpois(x=6, lambda); px6
px2 = dpois(x=0:2, lambda); px2
px8 = dpois(x=8, lambda); px8

#Distribucion Acumulada
pbinom(q=x, size=n, prob=p, lower.tail = TRUE)

#Cuartiles
qpois(p=0.25, lambda, lower.tail = T)

#Aleatorios
b=rpois(n=200,lambda);b

#Tabla de frecuencias
ta=table(b);ta
#ta=d$px;ta
#ta=px;ta
X=0:7
barplot(ta)

#Binomial
n = 12
p = 0.1
p = 0.5
p = 0.85



#Grafica de fdp
#Generar 1000 números aleatorios
#Tabla de Frecuencias
#Graficar

#Poisson
lambda = 0.3
lambda = 15
lambda de 50

#Grafica de fdp
#Generar 1000 números aleatorios
#Tabla de Frecuencias
#Graficar

#Geometrica
X=1:5
Y=X-1;Y

#Binomial negativa
r=2
X=r:5;X
Y=X-r;Y