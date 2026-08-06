#Probabilidad y estadística
#IE 3A
#fjds. Estadística UAA.
#getwd()
#d<- read.table(file="Datos1.txt", header=T, sep="\t")
#Seleccionar archivo
#d<-read.table(file.choose(), header=TRUE, sep="\t")
#Revisar datos
#d
#curve(x^2,-2,2) 
#sample(1:6,4, replace=T) 
#sample(c(1,0), 1, prob=c(0.3,0.7)) # 3 bolas blancas y 7 negras
# sample(c(1,0), 8, rep=T, prob=c(0.3,0.7))
#Función para acceso a columnas
#attach(d)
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

#Hojas de datos
a= matrix(c(1,0,1,0,0,1,22,64,34,52,16,51,4,4,1,2,3,5),nrow=6,ncol=3);a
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
colnames(a) = c("Género", "Edad", "Profesión"); a
quantile(a$Edad ,0.23)
#Función para acceso a columnas
attach(a)
#Nombre de las columnas Ventas reemplazar
names(a)
Género
a$Género
a[,1]

#Reemplazar palabras (ctrl+H)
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

pie(ta)
pie(ta,main="Género del estudiante")
pie(ta,col=rainbow(12),border = "green",main="Género del estudiante")

porcentaje=prop.table(ta)*100
Nom=paste(c("Femenino","Masculino"),". ",porcentaje,"%.", sep="");Nom

##c("Femenino", "masculino") -----> names(Genero)

pie(ta,col=rainbow(12),border = "green",main="Género del estudiante", sub="Fuente: Elaboración própia, 5A, Electrónica, UAA", labels = Nom )
pie(ta,col=rainbow(12),border = "green",density = 12,main="Género del estudiante")

#########################################################################
#########################################################################
#Variables cuantitativas.


#Histograma
?hist
#Varibles cuantitativas
hist(Edad, breaks = "Sturges", main="Estatura",sub="Fuente: Elaboración própia, 3A, Electrónica, UAA", ylab="Frecuencias", col=rainbow(12), border = "black",space =0)
hist(Edad, breaks = 3, main="Estatura",sub="Fuente: Elaboración própia, 3A, Electrónica, UAA", ylab="Frecuencias", col=rainbow(12), border = "black",space =0)

#Cuidado:masked (borrar R.history)

#Gráfica de puntos
?dotchart
dotchart(Edad, main="Estatura", xlab="Estaturas", ylab="Estudiante")
dotchart(Edad,  col ="green", pch = 12, gpch = 10,main="Estatura", xlab="Estaturas", ylab="Estudiante")

#Gráfica de caja y brazos
?boxplot
boxplot(Edad, main="Estatura de estudiantes", xlab="Estaturas")
boxplot(Edad~Género, main="Estatura de estudiantes", xlab="Estaturas")
boxplot(a[,c(2,3)], main="Peso de estudiantes", sub="Fuente: Elaboración própia, 3A, Electrónica, UAA", xlab="Estaturas")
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

(Edad)
(Edad)

library(psych)
describe(Edad)

##############################################################################
#Datos1
d<-read.table(file.choose(), header=T, sep="\t")
d
attach(d)



library(moments)
skewness(Edad)
?skewness

adj controlalajustificaci´ ondeltexto(0justificadoalaizquierda,0.5centrado,1justificadoaladerecha)
bg especificaelcolordelfondo(ej.:bg=¨ red",bg=¨ blue",...Lalistadelos657coloresdisponiblesse puedeverconcolors())
bty controlael tipodecajaquesedibujaalrededordelgr´ afico:¨ o","l","7",¨ c",¨ u"o"]"(lacajase pareceasurespectivocaracater);sibty="n"nosedibujalacaja
cex unvalorquecontrolael tama˜nodel textoys´ımbolosconrespectoalvalorpordefecto; lossiguientes par´ ametrostienenelmismocontrolparan´ umerosenlosejes,cex.axis,t´ ıtulosenlosejes,cex.lab, elt´ıtuloprincipal,cex.main,yelsubt´ıtulo,cex.sub
col controlael colorde los s´ ımbolos; comoencexestos son:col.axis,col.lab,col.mainy col.sub
font unenteroqueconrolaelestilodel texto(1:normal,2:cursiva,3:negrilla,4:negrillacursiva);como encexexisten:font.axis,font.lab,font.mainyfont.sub
las unenteroquecontrolalaorientaci´ ondeloscaracteresenlosejes(0:paraleloalosejes,1:horizontal, 2:perpendicularalosejes,3:vertical)
lty unenteroocaracterquecontrolael tipodelasl´ıneas;(1:s´ olida,2:quebrada,3:punteada,4:puntol´ınea,5: l´ınealarga-corta,6:dos l´ıneascortas),ounasecuenciadehasta8caracteres(entre"0"y "9")queespecificaalternativamentelalongitudenpuntosopixeles,deloselementosdibujadosylos blancos;porejemplolty="44"tendr´aelmismoefectoquelty=2
lwd unn´ umeroquecontrolalaanchuradelasl´ ıneas
mar unvectorcon4valoresnum´ ericosquecontrolaelespacioentrelosejesyelbordedelagr´ aficaenlaformac(inferior, izquierda, superior,derecha);losvalorespordefectosonc(5.1, 4.1,4.1, 2.1)
mfcol unvectordeltipoc(nr,nc)quedividelaventanagr´ aficacomounamatrizconnrfilasynccolumnas;lasgr´ aficassedibujansucesivamenteenlascolumnas(v´ easelasecci´ on4.1.2)
mfrow igualalanterior,perolasgr´aficassedibujanenlasfilas(versecci´ on4.1.2)
pch controlaeltipodes´ımbolo,yaseaunenteroentre1y25,ouncaracterentre¨ "(Fig.2)
ps unenteroquecontrolaeltama˜ no(enpuntos)detextosys´ımbolos
pty uncaracterqueespecificaeltipoderegi´ onagraficar,"s":cuadrada,"m":m´ axima
tck unvalorqueespecificalalongituddelosmarcadoresdeejecomounafracci´ondelaalturaoanchura m´aximadelgr´ afico;sitck=1sedibujaunarejilla
tcl unvalorqueespecificalalongituddelosmarcadoresdeejecomounafracci´ ondelaalturadeunal´ ınea detexto(pordefectotcl=-0.5)
xaxt sixaxt="n"elejexsecolocaperonosemuesttra(utilenconjunci´ onconaxis(side=1,...))
yaxt ifyaxt="n"elejeysecolocaperonosemuesttra(utilenconjunci´ onconaxis(side=2,...))

save.image()
