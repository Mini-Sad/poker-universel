Below is an example README in English that explains how to compile and run your experiments:

---

# Experiment Documentation for the Antimirror Method

This folder contains the necessary files to run a series of experiments to evaluate the **antimirror** method (Task D.2). The experiments are designed to measure:

- The computation time (in milliseconds) taken by the player using the antimirror method for decision-making.
- The win rate (score) of the team using the antimirror strategy compared to an aggressive strategy.

## Directory Structure

- **run_experiments.c**: The main file that simulates multiple games by varying the number of rounds and recording the results.
- **antimirroir.c / antimirroir.h**: Implementation of the antimirror method.
- **aggressive.c / aggressive.h**: Implementation of the aggressive strategy used for the opposing team.
- **README.md**: This documentation file.

## Compilation

To compile the experiment files, use the provided Makefile. A target has been added to build the experiments executable.

To compile, run:
```bash
make bin/experiments
```
This command will generate the `experiments` executable in the `bin` directory.

## Execution

To run the experiments and output the results in CSV format, execute:
```bash
./bin/experiments > results.csv
```

Each line in the generated CSV file will contain:
- The number of rounds (game length)
- The run number (iteration)
- A win indicator for the antimirror method (1 = win, 0 = loss)
- The total computation time (in milliseconds) for the antimirror decisions

## Results Analysis

You can use the data in `results.csv` to:
- Create graphs or tables showing the win rate of the antimirror team as a function of the number of rounds.
- Analyze the average computation time of the antimirror method's decisions.

This analysis will serve as the basis for your experiment report (`experience.pdf`), where you will detail:
- The experimental methodology
- The input parameters used
- The obtained results

## Additional Notes

- The experiments simulate games between two teams, where team 0 uses the antimirror method and team 1 uses the aggressive strategy.
- Parameters (such as the number of rounds and the number of cards) are defined in the code and can be modified to explore different scenarios.
- The random seed is initialized with `srand(time(NULL))` to ensure variability in the results.
