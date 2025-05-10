# Load CSV
data <- read.csv("results_exp1.csv")

# Aggregate data: average time and win rate per round count
library(dplyr)
summary <- data %>%
  group_by(rounds) %>%
  summarise(
    avg_time_ms = mean(total_time_ms),
    win_rate = mean(antimirroir_win),
    avg_cards_played = mean(cards_played)
  )

# Plot 1: Average Time per Number of Rounds
plot(summary$rounds, summary$avg_time_ms, type = "b", col = "blue",
     main = "Average Computation Time vs Number of Rounds",
     xlab = "Number of Rounds", ylab = "Average Time (ms)", pch = 19)
grid()

# Plot 2: Win Rate vs Number of Rounds
plot(summary$rounds, summary$win_rate, type = "b", col = "darkgreen",
     main = "Antimirroir Win Rate vs Number of Rounds",
     xlab = "Number of Rounds", ylab = "Win Rate", pch = 19, ylim = c(0, 1))
abline(h = 0.5, col = "red", lty = 2)  # reference line at 50%
grid()

# Plot 3: Average number of cards played
plot(summary$rounds, summary$avg_cards_played, type = "b", col = "purple",
     main = "Average Cards Played vs Number of Rounds",
     xlab = "Number of Rounds", ylab = "Average Cards Played", pch = 19)
grid()
