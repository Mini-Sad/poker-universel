# 🧪 Experimentation Setup — Task D.2

This README explains how to compile and run the experiments for evaluating the `antimirroir` strategy against the baseline `aggressive` strategy. Two experiments are conducted and logged automatically.

## 🗂 Directory Structure

research_22/
├── experiments/
│   ├── run_experiments.c      # Main file for experiments
│   ├── antimirroir.c/.h       # Your custom strategy implementation
│   ├── aggressive.c/.h        # Baseline strategy
│   ├── results_exp1.csv       # Output of Experiment 1
│   ├── results_exp2.csv       # Output of Experiment 2
│   ├── results_exp3.csv       # Output of Experiment 3

## 🧩 Description of Experiments

### ✅ Experiment 1: 1v1 Duel
- One player uses `antimirroir`, one uses `aggressive`.
- Each gets a hand of 4 cards from a balanced deck (10x `1`, 10x `2`).
- Game is repeated for rounds = 3 to 20.
- Outputs performance metrics: win rate, cards played, computation time.

### ✅ Experiment 2: 2v2 Team Battle
- Two `antimirroir` players vs. two `aggressive` players.
- Each gets 4 cards (total deck = 20 cards: 10x `1`, 10x `2`).
- Each round, all 4 players play one card (2 duels per round).
- Again repeated for rounds = 3 to 20.
- Same performance metrics are collected.

## ⚙️ Compilation

Make sure you're in the root of the project (where the `Makefile` is), then run:

    make bin/experiments

This will generate the executable in:

    bin/experiments

## 🚀 Running the Experiments

From the root of the project, simply run:

    ./bin/experiments

This will generate two result files in CSV format:

- results_exp1.csv — for Experiment 1  
- results_exp2.csv — for Experiment 2

Each file contains columns:

    rounds,run,antimirroir_win,total_time_ms,cards_played

## 📈 Visualization

You can use the R script provided (`graph_generator_TD2.R`) to generate a figure summarizing the results:

This will generate exp_res_plot.png with 6 plots comparing both experiments.

## 📎 Note

- You **do not need to modify any game logic or external headers**.
- All experiments are self-contained and reproducible(even though the csv files may vary a bit, especially the total_time_ms variable)
- See `experience.pdf` for full analysis of the results.
