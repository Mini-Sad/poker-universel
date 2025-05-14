# Load data
data_empirical_std <- read.csv("empirical_results_std_TC11.csv")        # from P_approx_2
data_empirical_alter <- read.csv("empirical_results_alter_TC11.csv")    # from P_approx_2_alter(n)
data_main_std <- read.csv("empirical_results_main_TC11.csv")            # P_approx_2_main(2,3,n)
data_main_alter <- read.csv("empirical_results_main_alter_TC11.csv")    # P_approx_2_alter_main(2,3,n)

# Extract columns
empirical_probabilities_std <- data_empirical_std$Probability
empirical_probabilities_alter <- data_empirical_alter$Probability
n_simulations <- data_main_std$n
empirical_probabilities_main_std <- data_main_std$Probability
empirical_probabilities_main_alter <- data_main_alter$Probability

# Theoretical probabilities from Task C.8
theoretical_probabilities <- c(
  1/15,  # (1,1)
  4/15,  # (1,2)
  4/15,  # (1,3)
  1/15,  # (2,2)
  4/15,  # (2,3)
  1/15   # (3,3)
)

# Names for the hands
hand_labels <- c("(1,1)", "(1,2)", "(1,3)", "(2,2)", "(2,3)", "(3,3)")

# Colors
empirical_col <- rgb(0.2, 0.6, 1, alpha=0.7)    # Light Blue
altered_col <- rgb(0.2, 1, 0.4, alpha=0.7)      # Light Green
theoretical_col <- rgb(1, 0, 0, alpha=0.5)      # Light Red

# Plot 1: Superposed Histograms
barplot(
  rbind(empirical_probabilities_std, empirical_probabilities_alter, theoretical_probabilities),
  beside = TRUE,
  names.arg = hand_labels,
  col = c(empirical_col, altered_col, theoretical_col),
  ylim = c(0, 0.3),
  main = "Empirical vs Altered vs Theoretical Distributions",
  xlab = "Hands (C2_1, C2_2)",
  ylab = "Probability",
  border = NA
)
legend("topright",
       legend = c("Empirical (Standard)", "Empirical (Altered)", "Theoretical"),
       fill = c(empirical_col, altered_col, theoretical_col),
       border = "black",
       bty = "n", cex = 0.8)

# Plot 2: Convergence Graph
plot(n_simulations, empirical_probabilities_main_std,
     type = "p", col = empirical_col, pch = 20, cex = 0.6,
     xlab = "Number of Simulations (n)",
     ylab = "Estimated Probability P((2,3))",
     main = "Convergence of Empirical Approximations",
     ylim = c(0, 0.5))
points(n_simulations, empirical_probabilities_main_alter,
       col = altered_col, pch = 17, cex = 0.6)
abline(h = 4/15, col = "red", lwd = 2, lty = 2) # Theoretical line

legend("topright",
       legend = c("Empirical (Standard)", "Empirical (Altered)", "Theoretical 4/15"),
       col = c(empirical_col, altered_col, "red"),
       pch = c(20, 17, NA),
       lty = c(NA, NA, 2),
       lwd = c(NA, NA, 2),
       bty = "n", cex = 0.8)
