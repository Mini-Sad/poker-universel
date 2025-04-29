# Task C.11 — Empirical, Altered Empirical, and Theoretical Comparison

## 1. Comparative Histogram of Distributions

- **Description**:  
We plotted a histogram comparing three distributions of possible hands:
  - The **standard empirical distribution** (light blue), based on uniform random sampling.
  - The **altered empirical distribution** (orange), using a modified sampling method for better variance control.
  - The **theoretical distribution** (red line), computed analytically.

- **Histogram**:

![Empirical vs Altered vs Theoretical](empirical_vs_altererd_vs_theoritical_dist_TC11.png)

- **Observations**:
  - All three distributions closely align overall.
  - Slight deviations appear for less frequent hands.
  - The altered empirical distribution shows slightly better agreement with the theoretical one, especially in the tail (rare hands), suggesting improved sampling uniformity.

---

## 2. Convergence Plot for Hand (2,3)

- **Description**:
  - We plotted how the estimated probability of drawing the hand (2,3), denoted \( P((2,3)) \), evolves as the number of simulations `n` increases.
  - The **black dots** represent the standard empirical estimates.
  - The **purple triangles** represent the altered empirical estimates.
  - A **red dashed line** marks the **theoretical probability**: \( \frac{4}{15} \approx 0.2667 \).

- **Convergence Plot**:

![Convergence of P((2,3))](convergence_of_empirical_approx_TC11.png)

- **Observations**:
  - Both empirical estimators converge to the theoretical probability.
  - The **altered empirical method** shows **faster convergence and less fluctuation** for small `n`.
  - The **standard method** displays more noise at the beginning but also converges correctly as `n` increases.
  - This behavior confirms the **Law of Large Numbers**.

---

## 3. General Analysis

- **Do both empirical approaches converge to the theoretical law?**  
  Yes, both methods show convergence

- **Is one faster or more stable?**  
  The **altered method is more stable**, especially with a small number of simulations. Its lower variance makes it preferable in practice.

- **Which method should be recommended?**  
  We recommend the **altered empirical approach** for its improved convergence and robustness, particularly when computational budget is limited.

- **Do the histograms reveal significant discrepancies?**  
  No significant discrepancies are observed. Minor deviations are attributed to randomness and diminish with more simulations.

---

# In summary:
- Both empirical methods validate the theoretical distribution through simulation.
- The altered method provides faster and smoother convergence.
