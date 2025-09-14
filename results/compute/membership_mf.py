import numpy as np
import matplotlib.pyplot as plt

x = np.linspace(0, 1, 1000)

def triangular(x, a, b, c):
    return np.maximum(0, np.minimum((x - a) / (b - a + 1e-8), (c - x) / (c - b + 1e-8)))

unstable = triangular(x, 0.0, 0.0, 0.5)
medium = triangular(x, 0.2, 0.5, 0.8)
stable = triangular(x, 0.5, 1.0, 1.0)

plt.figure(figsize=(8, 5))
plt.plot(x, unstable, color='black', label='Unstable')
plt.plot(x, medium, color='red', label='Medium')
plt.plot(x, stable, color='blue', label='Stable')

plt.xlabel("Mobility Factor", fontsize=24, fontweight='bold')
plt.ylabel("Degree", fontsize=24, fontweight='bold')

# Increase tick label size
plt.xticks(
    np.linspace(0, 1, 6),
    [f"{t:.1f}" for t in np.linspace(0, 1, 6)],
    fontsize=14
)
plt.yticks(np.linspace(0, 1, 6), fontsize=14)

plt.grid(True, linestyle='--', alpha=0.5)
plt.legend(
    loc='upper center',
    bbox_to_anchor=(0.5, 1.05),
    ncol=3,
    frameon=False,
    fontsize=12
)

plt.tight_layout()
plt.show()
