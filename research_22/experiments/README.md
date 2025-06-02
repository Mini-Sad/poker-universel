
## 🧪 Experimentation Setup — Task D.2

This README explains how to compile and run the experiments for evaluating the `antimirroir` strategy against the baseline `aggressive` strategy. Three experiments are conducted and logged automatically.

## 🗂 Directory Structure

research_22/
├── experiments/
│   ├── run_experiments.c         # Main experiment runner
│   ├── antimirroir.c/.h          # Our group's strategy implementation
│   ├── aggressive.c/.h           # Baseline strategy implementation
│   ├── results_exp1.csv          # Output of Experiment 1
│   ├── results_exp2.csv          # Output of Experiment 2
│   ├── results_exp3.csv          # Output of Experiment 3
│   ├── graph_generator_TD2.R     # R script for visualization
│   └── exp_res_plot.png          # Generated plot image

## 🧩 Description of Experiments

✅ Experiment 1: 1v1 Duel (cards 1 and 2)
- One player uses `antimirroir`, one uses `aggressive`.
- Each receives `2n` cards from a deck of 50% value 1, 50% value 2.
- 10 runs per round count `n` from 3 to 20.
- Measures: time, win rate, cards played.

✅ Experiment 2: 2v2 Team Match (cards 1 and 2)
- Two players per team: Team 0 = `antimirroir`, Team 1 = `aggressive`.
- Each player gets `2n` cards from a 50% 1 / 50% 2 deck.
- Same metrics as above.

✅ Experiment 3: 2v2 Team Match (cards 1 to 5)
- Same setup as Experiment 2.
- The deck is evenly split between values 1, 2, 3, 4, and 5.
- Tests strategy performance in more complex decision scenarios.

## ⚙️ Compilation

To compile all experiments, run from the root of the project:

    make bin/experiments

This will produce the executable:

    bin/experiments

## 🚀 Running the Experiments

To run all experiments and generate the three `.csv` files:

    ./bin/experiments

This produces( in directory you run the bin file):
- results_exp1.csv
- results_exp2.csv
- results_exp3.csv

Each file has the format:

    rounds, run, antimirroir_win, aggressive_win, total_time_ms_antimirroir, total_time_ms_aggressive, cards_played

## 📊 Visualization

You can generate the final summary graph using the R script(don't forget to put the csv files in the same directory):

    source("graph_generator_TD2.R")

This will generate `exp_res_plot.png` with:
- Time comparison per strategy
- Win rates for both strategies
- Cards played per experiment

## 📎 Notes

- All experiments are self-contained and reproducible(even though the csv files may vary a bit, especially the total_time_ms variables)
- See `experience.pdf` for detailed analysis and interpretation.
