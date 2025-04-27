# Task C.7 — Theoretical vs Empirical Comparison

## 1. Histogram conditioned on (1,2)

- **Description**:  
We plotted two superimposed histograms:
  - The **empirical histogram** of the conditional law of Player 2’s hand, obtained using `P_approx_2_1(1,2,n)` with a large `n` (e.g., `n = 1e6`).
  - The **theoretical histogram** calculated in Task C.5.

- **Histogram**:

![Empirical vs Theoretical Histogram](plot.png)

- **Observation**:
  - The empirical and theoretical bars are very close.
  - Small variations appear due to the randomness of the sampling (even with large `n`, slight fluctuations occur).
  - As `n` grows larger, the empirical histogram converges toward the theoretical histogram.

---

## 2. Scatter plot of (n, P_approx_2_1_main(2,3,1,2,n))

- **Description**:
  - We plotted a scatter plot showing the evolution of the estimated probability that (C₂₁, C₂₂) = (2,3), given (C₁₁, C₁₂) = (1,2), **as a function of the number of simulations** `n`.
  - A **horizontal red line** representing the **exact theoretical value** \( \frac{1}{3} \) was added.

- **Scatter plot**:

![Scatter Plot of P_approx_2_1_main](plot_main.png)

- **Observation**:
  - **At the beginning** (small `n`), the estimates are very spread out.
  - **As `n` increases**, the points concentrate around the theoretical value \( \frac{1}{3} \).
  - **Observed phenomenon**: *Law of Large Numbers* → the empirical estimator converges toward the true probability as \( n \to +\infty \).

---

## 3. General analysis

- **Histograms**:
  - Very good agreement between the theoretical and empirical distributions.
  - The discrepancy diminishes as the number of simulations increases.
  - This validates the Monte Carlo simulation method for probability approximation.

- **Scatter plot**:
  - The estimator \( P_{\text{approx}} \) is **unbiased** in the long run: it converges to the correct value.
  - Clear illustration of **stochastic convergence**.

---

# In summary:
- Simulation confirms the theoretical probabilities.
- Increasing the number of simulations improves the precision.
- Monte Carlo methods are powerful for approximating conditional probabilities when analytical calculations are complex.
