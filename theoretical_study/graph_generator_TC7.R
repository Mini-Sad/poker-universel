# Load the two CSV files
data <- read.csv("empirical_results.csv")
data_main <- read.csv("empirical_results_main.csv")

# Extract columns
empirical_probabilities <- data$Probability
n_simulations <- data_main$n
empirical_probabilities_main <- data_main$Probability

# Theoretical probabilities from Task C5
theoretical_probabilities <- c(
  1/6, # P((2,2) | (1,2))
  1/3, # P((1,3) | (1,2))
  1/3, # P((2,3) | (1,2))
  1/6  # P((3,3) | (1,2))
)
theoretical_main <- 1/3 # For hand (2,3)

# Empirical vs. Theoretical Histogram
hist(empirical_probabilities, breaks = 6, freq = FALSE, col = "lightblue",
     main = "Empirical vs. Theoretical Histogram",
     xlab = "Hands (C2_1, C2_2)")
# lines(density(empirical_probabilities), col = "blue", lwd = 2)
# lines(theoretical_probabilities, col = "red", lwd = 2)

# Scatter plot for P_approx_2_1_main
plot(n_simulations, empirical_probabilities_main, type = "p", col = "blue",
     main = "Scatter Plot of P_approx_2_1_main",
     xlab = "Number of Simulations", ylab = "Probability")
abline(h = theoretical_main, col = "red", lwd = 2, lty = 2)