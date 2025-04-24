main <-c("(1,1)","(1,2)","(1,3)","(2,1)","(2,2)","(2,3)","(3,3)")
probas <-c(0.066465,0.266398,0.266931,0.267009,0.066308,0.267037,0.066792)
barplot(probas,
        names.arg = main,
        col = "lightgreen",
        space = 0,
        ylim = c(0, 0.3),
        main = "Histogramme de la loi empirique",
        xlab = "Valeurs de (C1^1, C2^1)",
        ylab = "Probabilité")

probas2 <- c(1/15,4/15,4/15,4/15,1/15,4/15,1/15)

positions <- barplot(probas2, 
                     col="white", 
                     add = TRUE,
                     space = 0)


   
resultat <- read.table("approx_1_main_1_2.csv")

data <- read.table("approx_1_main_1_2.csv", col.names = c("n", "p"))
plot(data$n, data$p, type = "p")


p <- 0.267
abline(h=p,col="red",lty=1)

#On observe que les deux histogrammes se superposent 

#On constate que les nuages de point convergent tous vers la valeur 0.267 en superposant les nuages de point et la droite horizontale
#ON peut estimer que le joueur 1 a 26.7 % de chance de tirer la main (1,2)