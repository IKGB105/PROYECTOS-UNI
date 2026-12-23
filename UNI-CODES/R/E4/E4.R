rm(list = c(objects())) #-- Remove All

#fdp
x=seq(from = 0, to = 2, by =.1);x
fx=x/2;fx
plot(x,fx, type ="l", main ="Funcion de Densidad de probabilidad", sub="Elaboracion Propia 3°A Electronica")

#Distribucion Acumulada
Fx=1-exp(-x/2);Fx
plot(x,Fx,type="l",  main = "Función de Distribución Acumulada", sub = "Elaboración Propia 3°A Electrónica", xlab = "x", ylab = "F(x)")

#Probabilidades:
#P(X<2)
x = 2

#P(X > 10)
Fx= 1-(1-exp(-x/2));Fx

#P(1 < X < 5)
x = 1
Fx1 = 1-exp(-x/2);Fx1

x = 5
Fx2 = 1-exp(-x/2);Fx2

Fx2-Fx1

?distributions
x=seq(from=0,to=1,by=0.1);x
fx = dunif(x, min = 0, max = 1);fx
plot(x,fx, type ="l", main ="Funcion de Densidad de probabilidad", sub="Elaboracion Propia 3°A Electronica")

#Probabilidades:
#P(X<0.5)
x=0.5
Fx = punif(q=x, min = 0, max = 1, lower.tail = TRUE); Fx

#Quartil
qunif(p=0.25, min = 0, max = 1, lower.tail = TRUE)

#Numeros aleatorios
rn= runif(n=100, min = 0, max = 1);rn

#Histograma
#?hist

hist(rn, breaks ="Sturges", main="U(0,1)", sub="Fuente", col =rainbow(10))
hist(rn, breaks =5, main="U(0,1)", sub="Fuente", col =rainbow(10))

#Normal
media = 1.75
desve = 0.05
x=seq(from=0,to=1,by=0.1);x
fx = dnorm(x, mean = media, sd = desve)
plot(x,fx, type ="l", main ="Funcion de Densidad de probabilidad", sub="Elaboracion Propia 3°A Electronica", col=rainbow(10))

pnorm(q, mean = 0, sd = 1, lower.tail = TRUE)
qnorm(p, mean = 0, sd = 1, lower.tail = TRUE)
rnorm(n, mean = 0, sd = 1)

#Normal Estandar
x=seq(from=-4,to=4,by=0.1);x
fx = dnorm(x, mean = 0, sd = 1)
plot(x,fx, type ="l", main ="Distribucion normal Estandar", sub="Elaboracion Propia 3°A Electronica", col=rainbow(10))

#Exponencial
media = 1.75
desve = 0.05
x=seq(from=0,to=1,by=0.1);x
fx = dnorm(x, mean = media, sd = desve)
plot(x,fx, type ="l", main ="Funcion de Densidad de probabilidad", sub="Elaboracion Propia 3°A Electronica", col=rainbow(10))

dexp(x, rate = 1)
pexp(q, rate = 1, lower.tail = TRUE)
qexp(p, rate = 1, lower.tail = TRUE)
rexp(n, rate = 1)

lambda = 2
media = 1/lambda
desve = sqrt(1/(lambda^2))

#4 por que son mas sesgadas
LI = media-4*desve
LS = media+4*desve

x=seq(from=LI,to=LS,by=0.001);x
fx = dexp(x, rate = lambda);fx
plot(x,fx, type ="l", main ="Funcion de Densidad de probabilidad", sub="Elaboracion Propia 3°A Electronica", col=rainbow(10))



lambda = 8
media = 1/lambda
lambda2 = 1/3; lambda2
desve = sqrt(1/(lambda^2))

#4 por que son mas sesgadas
LI = media-6*desve
LS = media+6*desve

x=seq(from=0,to=3,by=0.001);x

media = 8
x=3
lambda2 = 1/media; lambda2
fx = pexp(q=x, rate = lambda2);fx
y =0.7134952
y-fx
plot(x,fx, type ="l", main ="Funcion de Densidad de probabilidad", sub="Elaboracion Propia 3°A Electronica", col=rainbow(10))


?distribution
dgamma(x, shape, rate = 1, scale = 1/rate)
pgamma(q, shape, rate = 1, scale = 1/rate)
qgamma(p, shape, rate = 1, scale = 1/rate, lower.tail = TRUE)
rgamma(n, shape, rate = 1, scale = 1/rate)

lambda = 1/5
forma =2
media = forma/lambda
desve = sqrt(forma/(lambda^2))

LI = 0
LS = media+4*desve

x=seq(from=LI,to=LS,by=0.001);x
fx = dgamma(x, shape=forma, rate = lambda);fx
dexp(x, rate= lambda);fx
plot(x, fx, type="l", main ="Funcion gamma(2,0.5)", sub="Elaboracion Propia 3°A Electronica", col=rainbow(10))

#Distribucion acumulada
Fx = pgamma(q=x, shape=forma, rate = lambda)
plot(x, Fx, type="l", main ="Funcion acumulada gamma(2,0.5)", sub="Elaboracion Propia 3°A Electronica", col=rainbow(10))

#Perscentiles
qgamma(p=.25, shape=forma, rate = lambda, lower.tail = TRUE) #4.80
qgamma(p=.50, shape=forma, rate = lambda, lower.tail = TRUE) #8.3917
qgamma(p=.75, shape=forma, rate = lambda, lower.tail = TRUE) #13.46317

#Numeros aleatorios
rn = rgamma(n=1000, shape = forma, rate = lambda)
rexp(n=1000, rate = lambda); rn
hist(rn, breaks ="Sturges", main="U(0,1)", sub="Fuente", col =rainbow(10))
hist(rn, breaks =5, main="U(0,1)", sub="Fuente", col =rainbow(10))

#7.
# Parámetros
lambda <- 1 / 5  # Tasa de falla (fallas por hora)

# (1) Tiempo medio y desviación estándar para que fallen 2 componentes
forma <- 2
media2 <- forma / lambda; media2 #10
desv2 <- sqrt(forma/(lambda^2));desv2 #7.071068

# (2) Probabilidad de que transcurran 12 horas antes de que fallen 2 componentes
prob12_2 <- 1 - pgamma(12, shape = forma, rate = lambda); prob12_2 #0.3084

# (3) Tiempo medio y desviación estándar para que fallen 3 componentes
forma2 <- 3;
media3 <- forma2 / lambda; media3 #15
desv3 <- sqrt(forma2/(lambda^2)); desv3 #8.66

# (4) Probabilidad de que transcurran 20 horas antes de que fallen 3 componentes
prob20_3 <- 1 - pgamma(20, shape = forma2, rate = lambda); prob20_3 # 0.2381

# (5) Probabilidad de que transcurran 4 horas antes de que falle el primer componente
prob4_1 <- 1 - pexp(4, rate = lambda); prob4_1  #0.4493

# (6) Probabilidad de que transcurran entre 5 y 7 horas antes de que falle el primer componente
prob5_7 <- pexp(7, rate = lambda) - pexp(5, rate = lambda); prob5_7 #0.12

