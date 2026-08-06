#Probabilidad y estadística
#IE 3A
#fjds. Estadística UAA.
#getwd()
#d= read.table(file="Datos1.txt", header=T, sep="\t")
#Seleccionar archivo
rm(list = c(objects())) #-- Remove All
library(RcmdrMisc)

d=read.table(file.choose(), header=TRUE, sep="\t")
#Revisar datos
d
X
#curve(x^2,-2,2) 
#sample(1:6,4, replace=T) 
#sample(c(1,0), 1, prob=c(0.3,0.7)) # 3 bolas blancas y 7 negras
# sample(c(1,0), 8, rep=T, prob=c(0.3,0.7))
#Función para acceso a columnas
d=read.table(file.choose(), header=TRUE, sep="\t")
d
attach(d)
#Nombre de las columnas Ventas reemplazar
#names(d)
#[1] "Ventas"         "Antiguedad"     "Potencial"      "GastosPubl"    
# media<-function(x){sum(x)/length(x)}; y<-1:100; media(y) 
#Ruta de R
getwd()
#Amplitud en pantalla.
options(width=60)
options(width=40)
#Secuencias
?seq
seq(from = 1, to = 10, by = 2)
#Repeticiones
?rep
rep(x=1:3, times = 2, each = 3)
rep(x=1:3, times = 2, each = 3)
rep(seq(2,20,by=2),2)
rep(seq(2,20,by=2),2,each = 3) 
######################################################
######################################################
#Análisis para variables aleatorias continuas.
#fdp
?seq
x=seq(from = 0, to = 2, by =.1);x
fx=x/2;fx
?plot
plot(x,fx, type="l", main="Función de densidad de probabilidad", sub="Fuente: Elaboración propia")

#Distribución acumulada
exp(-2)
"p" for points,

"l" for lines,

"b" for both,

"c" for the lines part alone of "b",

"o" for both ‘overplotted’,

"h" for ‘histogram’ like (or ‘high-density’) vertical lines,

"s" for stair steps,

"S" for other steps, see ‘Details’ below,

"n" for no plotting.







#########################################
#########################################
#Momentos
d=read.table(file.choose(), header=TRUE, sep="\t")
d
attach(d)
names(d)
"X"  "px"
#"X"  "px"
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
help(barplot)
?barplot
#barplot(height, width = 1, space = NULL,
#        names.arg = NULL, legend.text = NULL, beside = FALSE,
#        horiz = FALSE, density = NULL, angle = 45,
#        col = NULL, border = par("fg"),
#        main = NULL, sub = NULL, xlab = NULL, ylab = NULL,

#Tabla de frecuencias
#ta=table(Género)
#ta=d$px;ta
ta=px;ta
barplot(ta, names.arg =X)
barplot(ta, names.arg =X,main="Distribución de probabilidad de X",ylab="p(x)",xlab="X", sub="Fuente: Elaboración própia, 5A, Electrónica, UAA")
barplot(ta, names.arg =X,main="Distribución de probabilidad de X",ylab="p(x)",xlab="X", sub="Fuente: Elaboración própia, 5A, Electrónica, UAA", col=rainbow(n=length(px)),border = par("fg")) 
#c("blue","coral")
barplot(ta,main="Género del estudiante",ylab="Frecuencias", col="brown", border = "green",space =0)

#Función de distribución acumulada
library(RcmdrMisc)
fdpa=cumsum(px);fdpa
x=X
#x=1:5
plotDistr(x=x, p=fdpa, discrete=T, cdf=T)
plotDistr(x=x, p=fdpa, discrete=T, cdf=T,main="Distribución acumulada", ylab="F(x)",xlab="X", sub="Fuente: Elaboración própia, 5A, Electrónica, UAA")

F = ecdf(fdpa)
F
plot(F, las=1, main='')

#Tabla de resultados
tr=cbind(X,px,fdpa)
tr
#######
#######
#Distribución binomial
d=read.table(file.choose(), header=TRUE, sep="\t")
d
attach(d)
names(d)
"X"  "px"
#"X"  "px"
#Parámetros
n=10
p=0.5
X=0:10
px=dbinom(x=X, size=n, prob=p);px
?binomial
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
help(barplot)
?barplot
#barplot(height, width = 1, space = NULL,
#        names.arg = NULL, legend.text = NULL, beside = FALSE,
#        horiz = FALSE, density = NULL, angle = 45,
#        col = NULL, border = par("fg"),
#        main = NULL, sub = NULL, xlab = NULL, ylab = NULL,

#Tabla de frecuencias
#ta=table(Género)
#ta=d$px;ta
ta=px;ta
barplot(ta, names.arg =X)
barplot(ta, names.arg =X,main="Distribución Binomial(n=10,p=0.5)",ylab="p(x)",xlab="X", sub="Fuente: Elaboración própia, UAA")
barplot(ta, names.arg =X,main="Distribución Binomial(n=10,p=0.5)",ylab="p(x)",xlab="X", sub="Fuente: Elaboración própia, UAA", col=rainbow(n=length(px)),border = par("fg")) 
#c("blue","coral")
barplot(ta,main="Distribución Binomial(n=10,p=0.5)",ylab="p(x)", col="brown", border = "green",space =0)

#Función de distribución acumulada
library(RcmdrMisc)
Fx=cumsum(px);Fx
x=X
#x=1:5
plotDistr(x=x, p=Fx, discrete=T, cdf=T)
plotDistr(x=x, p=Fx, discrete=T, cdf=T,main="Distribución acumulada", ylab="F(x)",xlab="X", sub="Fuente: Elaboración própia, 5A, Electrónica, UAA")

F = ecdf(Fx)
F
plot(F, las=1, main='')

#Tabla de resultados
tr=cbind(X,px,Fx)
tr
px6=dbinom(x=6, size=n, prob=p);px6
px2=sum(dbinom(x=0:2, size=n, prob=p));px2
px8=sum(dbinom(x=8:n, size=n, prob=p));px8
#Distribución acumulada
pbinom(q=x, size=n, prob=p, lower.tail = TRUE)
#Cuartil(percentiles)
qbinom(p=.25, size=n, prob=p, lower.tail = TRUE)
#Numeros aleatorios
b=rbinom(n=200, size=n, prob=p);b



##################################
##################################
#######
#######
#Distribución Poisson
d=read.table(file.choose(), header=TRUE, sep="\t")
d
attach(d)
names(d)
"X"  "px"
#"X"  "px"
#Parámetros
lambda=2
X=0:15

?Poisson
px=dpois(x=X, lambda=lambda);px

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
help(barplot)
?barplot
#barplot(height, width = 1, space = NULL,
#        names.arg = NULL, legend.text = NULL, beside = FALSE,
#        horiz = FALSE, density = NULL, angle = 45,
#        col = NULL, border = par("fg"),
#        main = NULL, sub = NULL, xlab = NULL, ylab = NULL,

#Tabla de frecuencias
#ta=table(Género)
#ta=d$px;ta
ta=px;ta
barplot(ta, names.arg =X)
barplot(ta, names.arg =X,main="Distribución Poisson(2)",ylab="p(x)",xlab="X", sub="Fuente: Elaboración própia, UAA")
barplot(ta, names.arg =X,main="Distribución Poisson(2)",ylab="p(x)",xlab="X", sub="Fuente: Elaboración própia, UAA", col=rainbow(n=length(px)),border = par("fg")) 
#c("blue","coral")
barplot(ta,main="Distribución Poisson(2)",ylab="p(x)", col="brown", border = "green",space =0)

#Función de distribución acumulada
library(RcmdrMisc)
Fx=ppois(q=X, lambda=lambda, lower.tail = TRUE);Fx
#X=1:5
plotDistr(x=X, p=Fx, discrete=T, cdf=T)
plotDistr(x=X, p=Fx, discrete=T, cdf=T,main="Distribución acumulada", ylab="F(x)",xlab="X", sub="Fuente: Elaboración própia, 5A, Electrónica, UAA")

F = ecdf(Fx)
F
plot(F, las=1, main='')

#Tabla de resultados
tr=cbind(X,px,Fx)
tr

px=dpois(x=X, lambda=lambda);px
px6=dpois(x=6, lambda=lambda);px6
px2=sum(dpois(x=0:2, lambda=lambda));px2
px8=sum(dpois(x=8, lambda=lambda));px8

#Cuartil(percentiles)
qpois(p=0.25, lambda=lambda, lower.tail = TRUE)

#Numeros aleatorios
b=rpois(n=200, lambda=lambda);b
#Tabla de frecuencias
ta=table(b);ta
#ta=d$px;ta
#ta=px;ta
X=0:7
barplot(ta)
barplot(ta, names.arg =X,main="Distribución Poisson(2)",ylab="p(x)",xlab="X", sub="Fuente: Elaboración própia, UAA")

Binomial
n=12
p=0.1
p=0.5
p=0.85
Grafica de fdp
Generar 1000 números aleatorios.
Tabla de frecuencias
Graficar

Poisson
lambda=0.3
lambda=15
lambda=50
Grafica de fdp
Generar 1000 números aleatorios.
Tabla de frecuencias
Graficar

##################################################
################################################
#######Geométrica
?distributions
dgeom(x, prob, log = FALSE)
pgeom(q, prob, lower.tail = TRUE, log.p = FALSE)
qgeom(p, prob, lower.tail = TRUE, log.p = FALSE)
rgeom(n, prob)

X=1:6
Y=X-1;Y
dgeom(x=Y, prob=0.01)

X=10
Y=X-1;Y
round(dgeom(x=Y, prob=0.5),4)

######################################
#Binomial negativa
dnbinom(x, size, prob, mu, log = FALSE)
pnbinom(q, size, prob, mu, lower.tail = TRUE, log.p = FALSE)
qnbinom(p, size, prob, mu, lower.tail = TRUE, log.p = FALSE)
rnbinom(n, size, prob, mu)

r=4
p=0.01
X=r:500;X
Y=X-r;Y
dnbinom(x=Y, size=r, prob=p)

#Probabilidades particulares
r=3
p=0.5
X=10;X
Y=X-r;Y
dnbinom(x=Y, size=r, prob=p)

##################################################
#Hojas de datos
a= matrix(c(1,0,1,0,0,1,22,64,34,52,16,51,4,4,1,2,3,5),nrow=6,ncol=3);a
a
#sumas y sumas acumuladas
sum(a)
cumsum(a)
length(a)
#ordena en orden creciente
sort(a)  
#orden inverso
rev(a)

#Otros
max(a) 
min(a) 

mean(a)
median(a)
var(a)
sd(a)
range(a)
diff(range(a))
quantile(Edad ,0.23)

?quantile
#Por default type=7
#Minitab type=6

#producto y productos acumulados 
prod(a[,2]) 
cumprod(a[,2])
22
22*64
22*64*34
round(x, n)

#Cuartiles
quantile(a)
summary(a)
by(a[,2],a[,3], FUN=summary)

#[renglón,columna]
sum(a[,1])
sum(a[1,])
which.max(x)
which.min(x)


colSums(a)
colMeans(a)
rowSums(a)
rowMeans(a)
sd(a[,2])
sum(a[,2])
length(a)
length(a[,2])

#Matriz en una hoja de datos
a=as.data.frame(a)
colnames(a) = c("Género", "Edad", "Profesión")
a
quantile(a$Edad ,0.23)

#Función para acceso a columnas
attach(a)
quantile(Edad ,0.23)

#Nombre de las columnas Ventas reemplazar
names(a)
[1] "Género"    "Edad"      "Profesión"
Género
a$Género
a[,1]

#Reemplazar palabras (ctrl+H)
#Run - correr ctrl+R
#Limpiar consola ctrl+L

sum(Edad)
y=sum(Edad)/length(Edad)
y
mean(Edad)

#####################################
#####################################
colors()


#Gráfica de barras
help(barplot)
?barplot
#barplot(height, width = 1, space = NULL,
#        names.arg = NULL, legend.text = NULL, beside = FALSE,
#        horiz = FALSE, density = NULL, angle = 45,
#        col = NULL, border = par("fg"),
#        main = NULL, sub = NULL, xlab = NULL, ylab = NULL,

#Tabla de frecuencias
ta=table(Género)
ta
barplot(ta, names.arg =c("Femenino","Masculino"))
barplot(ta, names.arg =c("Femenino","Masculino"),main="Género del estudiante",ylab="Frecuencias",xlab="Género", sub="Fuente: Elaboración própia, 5A, Electrónica, UAA")
barplot(ta, names.arg =c("Femenino","Masculino"),main="Género del estudiante",ylab="Frecuencias",xlab="Género", sub="Fuente: Elaboración própia, 5A, Electrónica, UAA", col=c("blue","coral"),border = par("fg")) 
#c("blue","coral")
barplot(ta,main="Género del estudiante",ylab="Frecuencias", col="brown", border = "green",space =0)

#Gráfica de sectores
?pie
#pie(x, labels = names(x), edges = 200, radius = 0.8,
#    clockwise = FALSE, init.angle = if(clockwise) 90 else 0,
#    density = NULL, angle = 45, col = NULL, border = NULL,
#    lty = NULL, main = NULL, ...)

ta=table(Género)
ta

pie(ta)
pie(ta,main="Género del estudiante")
pie(ta,col=rainbow(12),border = "green",main="Género del estudiante")

porcentaje=prop.table(ta)*100
Nom=paste(c("Femenino","Masculino"),". ",porcentaje,"%.", sep="");Nom
##c("Femenino","Masculino")---->  names(Genero)
pie(ta,col=rainbow(12),border = "green",main="Género del estudiante", sub="Fuente: Elaboración própia, 5A, Electrónica, UAA", labels = Nom )
pie(ta,col=rainbow(12),border = "green",density = 12,main="Género del estudiante")

#########################################################################
#########################################################################
#Variables cuantitativas.


#Histograma
?hist
#Varibles cuantitativas
hist(Edad, breaks = "Sturges", main="Estatura", sub="Fuente: Electrónica 3A, UAA.",ylab="Frecuencias", col=rainbow(12), border = "black",space =0)
hist(Edad, breaks = 3, main="Estatura",sub="Fuente: Electrónica 3A, UAA.",ylab="Frecuencias", col=rainbow(12), border = "black",space =0)

#Cuidado:masked (borrar R.history)

#Gráfica de puntos
?dotchart
dotchart(Edad, main="Estatura", xlab="Estaturas", ylab="Estudiante")
dotchart(Edad,  col ="green", pch = 12, gpch = 10,main="Estatura", xlab="Estaturas", ylab="Estudiante")

#Gráfica de caja y brazos
?boxplot
boxplot(Edad, main="Estatura de estudiantes", sub="Fuente: Electrónica 3A, UAA.",xlab="Estaturas")
boxplot(Edad~Género, main="Estatura de estudiantes", sub="Fuente: Electrónica 3A, UAA.", xlab="Estaturas")
boxplot(a[,c(2,3)], main="Peso de estudiantes", sub="Fuente: Electrónica 3A, UAA.", xlab="Estaturas")
a





Edad
sum(Edad)
mean(Edad)
sd(Edad)
median(Edad)
quantile(Edad,0.25)
summary(Edad)
IQR(Edad)
max(Edad)
min(Edad)
objects() 

library(psych)
describe(Edad)

###################################
#Datos1
d<-read.table(file.choose(), header=TRUE, sep="\t")
d
attach(d)


library(moments)
skewness(Edad)
?skewness
