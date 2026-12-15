# Lorenz Phase Space

A C++ and Python simulation that tracks how **10,000 closely grouped particles** diverge into chaos inside the 3D Lorenz system. The numerical solver runs in parallel using **OpenMP**, and a **Python** script handles summary statistics and 3D plotting.

---

## How It Works

The simulation integrates the three coupled differential equations of the Lorenz system:

$$\frac{dx}{dt} = \sigma(y - x), \qquad \frac{dy}{dt} = x(\rho - z) - y, \qquad \frac{dz}{dt} = xy - \beta z$$

Using standard chaotic parameters ($\sigma = 10.0$, $\rho = 28.0$, $\beta = 8/3$):

1. **Particle Initialization:** 10,000 starting points are generated around `(1.0, 1.0, 1.0)` with small random Gaussian offsets ($\mu = 0.0$, $\sigma = 0.001$) using `std::mt19937`.
2. **Numerical Integration:** Each particle is stepped forward using a custom **4th-order Runge-Kutta (RK4)** solver with $\Delta t = 0.01$ up to $t = 50.0$ ($5{,}000$ steps total).
3. **Visualization:** A Python script reads the exported coordinates, prints basic bounds (`min`, `max`, `mean`, `std`), and renders either a single particle path or the full 10,000-particle snapshot.

---

## Key Implementation Choices

* **OpenMP Parallelism:** Because particles never collide or interact with one another, all 10,000 RK4 updates at each time step are split across CPU threads via `#pragma omp parallel for`. Particle generation stays single-threaded since `std::mt19937` is not thread-safe and initializing 10,000 points takes less than a millisecond.
* **Stride Sampling for Disk I/O:** Writing all 10,000 particles across all 5,000 steps would dump 50 million rows (~1.5–3 GB) to disk. Saving every 10th step (`stride = 10`) reduces the output to 500 snapshots (5 million rows, ~150–250 MB) while keeping the 3D trajectories smooth.

---

## Phase-Space Results

| Single Particle Path (`id_particle = 0`) | 10,000-Particle Cloud at $t = 25.0$ (`step = 2500`) |
| :---: | :---: |
| ![Single Trajectory](assets/single_trajectory.png) | ![Particle Cloud](assets/particle_cloud.png) |
| *Trajectory of one particle looping around both attractor lobes.* | *Spread of the initial particle cloud across the attractor after 2,500 steps.* |

---

## Repository Structure

```text
lorenz-phase-space/
├── assets/
│   ├── particle_cloud.png
│   └── single_trajectory.png
├── scripts/
│   └── plot.py                # Statistics summary and 3D Matplotlib plots
├── src/
│   └── main.cpp               # C++ RK4 + OpenMP simulation engine
├── .gitignore
├── README.md
└── requirements.txt
```

---

## Build & Run

Run all commands from the repository root (`lorenz-phase-space/`).

1. **Compile and run the C++ simulation:**

   ```bash
   g++ -O3 -fopenmp src/main.cpp -o main
   ```

   ```bash
   # Linux / macOS
   ./main

   # Windows
   main.exe
   ```

   This generates `trajectories.csv` in the repository root.

2. **Install Python dependencies and run the visualization:**

   ```bash
   pip install -r requirements.txt
   python scripts/plot.py
   ```

   When prompted, enter `single` to plot the trajectory of `id_particle = 0`, or press `Enter` to render the full 10,000-particle cloud at `step = 2500`.

---

## Usage & Rights

**All Rights Reserved.** This repository is published for portfolio and reference purposes only. You may inspect it as a guide, but copying, redistributing, or submitting this code as your own work is not permitted without explicit permission.