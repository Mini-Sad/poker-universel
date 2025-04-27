# Load the two CSV files
data <- read.csv("empirical_results.csv")
data_main <- read.csv("empirical_results_main.csv")

# Extract columns
empirical_probabilities <- data$Probability
n_simulations <- data_main$n
empirical_probabilities_main <- data_main$Probability

# Theoretical probabilities from Task C5
theoretical_probabilities <- c(
    0,    # P((1,1) | (1,2))
  1/6,    # P((1,2) | (1,2))
  1/3,    # P((1,3) | (1,2))
    0,    # P((2,2) | (1,2))
  1/3,    # P((2,3) | (1,2))
  1/6     # P((3,3) | (1,2))
)
theoretical_main <- 1/3 # For hand (2,3)

# Set the names of the hands
hand_labels <- c("(1,1)", "(1,2)", "(1,3)", "(2,2)", "(2,3)", "(3,3)")

# Colors
empirical_col <- rgb(0.5, 0, 0.5, alpha=0.7) # Purple
theoretical_col <- rgb(0, 0.5, 1, alpha=0.5) # Light Blue

# Empirical vs. Theoretical Histogram
bar_centers <- barplot(empirical_probabilities, 
     col = empirical_col,
     main = "Empirical vs. Theoretical Histogram",
     names.arg = hand_labels,
     xlab = "Hands", 
     ylab = "Probability",
     ylim = c(0, 0.4),
     border = NA
)
barplot(theoretical_probabilities, col = theoretical_col, add = TRUE, 
        beside = FALSE, border = "black", density = 20, angle = 45)

legend("topright", legend = c("Empirical", "Theoretical"),
       fill = c(empirical_col, theoretical_col),
       border = "black", bty = "n", cex = 0.8)

# Scatter plot for P_approx_2_1_main
plot(n_simulations, empirical_probabilities_main, type = "p", 
     col = rgb(0, 0, 1, alpha=0.4),
     main = "Convergence of Estimated Probability P((2,3)|(1,2))",
     xlab = "Number of Simulations", 
     ylab = "Estimated Probability",
     pch = 20, cex = 0.6)
abline(h = theoretical_main, col = "red", lwd = 2, lty = 2)
legend("topright", legend = "Theoretical Probability (1/3)", 
       col = "red", lty = 2, lwd = 2, bty = "n", cex = 0.8)
