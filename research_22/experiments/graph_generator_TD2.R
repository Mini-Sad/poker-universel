# Save high-resolution plot
png("exp_res_plot.png", width = 2600, height = 3200, res = 300)

# Load and process results
process_summary <- function(file) {
  data <- read.csv(file)
  aggregate(cbind(
    total_time_ms_antimirroir,
    total_time_ms_aggressive,
    antimirroir_win,
    aggressive_win,
    cards_played
  ) ~ rounds, data = data, FUN = mean)
}

exp1 <- process_summary("results_exp1.csv")
exp2 <- process_summary("results_exp2.csv")
exp3 <- process_summary("results_exp3.csv")

# Rename columns
colnames(exp1) <- colnames(exp2) <- colnames(exp3) <- c(
  "rounds", "time_anti", "time_aggr", "win_anti", "win_aggr", "cards_played"
)

# Set up plotting layout: 3 rows x 3 columns
par(mfrow = c(3, 3), mar = c(5, 6, 3, 2))

# Helper: plot average computation time
plot_time <- function(summary, title) {
  plot(summary$rounds, summary$time_anti, type = "b", col = "blue", pch = 19, cex = 0.7,
       main = title, xlab = "Rounds", ylab = "Avg Time (ms)", lwd = 2)
  lines(summary$rounds, summary$time_aggr, type = "b", col = "orange", pch = 17, cex = 0.7, lwd = 2)
  legend("topleft", legend = c("Antimirroir", "Aggressive"),
         col = c("blue", "orange"), lty = 1, pch = c(19, 17), bty = "n")
}

# Helper: plot win rates side-by-side
plot_winrate <- function(summary, title) {
  plot(summary$rounds, summary$win_anti, type = "b", col = "darkgreen", pch = 19, cex = 0.7,
       main = title, xlab = "Rounds", ylab = "Win Rate", ylim = c(0, 1), lwd = 2)
  lines(summary$rounds, summary$win_aggr, type = "b", col = "red", pch = 17, cex = 0.7, lwd = 2)
  abline(h = 0.5, col = "gray", lty = 2, lwd = 1.5)
  legend("bottomright", legend = c("Antimirroir", "Aggressive"),
         col = c("darkgreen", "red"), lty = 1, pch = c(19, 17), bty = "n")
}

# Helper: plot cards played
plot_cards <- function(summary, title) {
  plot(summary$rounds, summary$cards_played, type = "b", col = "purple", pch = 19, cex = 0.7,
       main = title, xlab = "Rounds", ylab = "Avg Cards Played", lwd = 2)
}

# --- EXPERIMENT 1 ---
plot_time(exp1, "Exp1: Time per Strategy")
plot_winrate(exp1, "Exp1: Win Rate (Antimirr vs Aggress)")
plot_cards(exp1, "Exp1: Cards Played")

# --- EXPERIMENT 2 ---
plot_time(exp2, "Exp2: Time per Strategy")
plot_winrate(exp2, "Exp2: Win Rate (Antimirr vs Aggress)")
plot_cards(exp2, "Exp2: Cards Played")

# --- EXPERIMENT 3 ---
plot_time(exp3, "Exp3: Time per Strategy")
plot_winrate(exp3, "Exp3: Win Rate (Antimirr vs Aggress)")
plot_cards(exp3, "Exp3: Cards Played")

# Save output
dev.off()
