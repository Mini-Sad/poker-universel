#Vithuson Vaithilingam

main <-c("(0,0)","(0,1)","(1,0)","(1,1)")
probatheorique <-c(0.5,0,0,0.5)
probacalcule <- c(0.5170,0.0000,0.0000,0.4830)
empirical_col <- rgb(0.5, 0, 0.5, alpha=0.7) 
theoretical_col <- rgb(0, 0.5, 1, alpha=0.5) 


bar_centers <- barplot(probatheorique, 
                       col = empirical_col,
                       main = "Empirical vs. Theoretical Histogram",
                       names.arg = main,
                       xlab = "Cas", 
                       ylab = "Probability",
                       ylim = c(0, 1),
                       border = NA
)
barplot(probacalcule , col = theoretical_col, add = TRUE, 
        beside = FALSE, border = "black", density = 20, angle = 45)




