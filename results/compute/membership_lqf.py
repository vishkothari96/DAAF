import numpy as np
import matplotlib.pyplot as plt

x = np.linspace(0, 1, 1000)

# Manually define low to have a flat top
low = np.piecewise(
    x,
    [x <= 0.6, (x > 0.6) & (x <= 0.7), x > 0.7],
    [1.0, lambda x: 1 - (x - 0.6) / 0.1, 0.0]
)

# Standard triangle for medium and high
def triangular(x, a, b, c):
    return np.maximum(0, np.minimum((x - a) / (b - a + 1e-8), (c - x) / (c - b + 1e-8)))

medium = triangular(x, 0.6, 0.8, 1.0)
high   = triangular(x, 0.8, 1.0, 1.0)

# Plot
plt.figure(figsize=(8, 5))
plt.plot(x, low,    color='black', label='Low')
plt.plot(x, medium, color='red',   label='Medium')
plt.plot(x, high,   color='blue',  label='High')

plt.xlabel("Link Quality Factor", fontsize=24, fontweight='bold')
plt.ylabel("Degree",               fontsize=24, fontweight='bold')

# Increase tick label size
plt.xticks(
    np.linspace(0, 1, 6),
    [f"{t:.1f}" for t in np.linspace(0, 1, 6)],
    fontsize=14
)
plt.yticks(np.linspace(0, 1, 6), fontsize=14)

plt.grid(True, linestyle='--', alpha=0.5)
plt.legend(loc='center left', fontsize=12)

plt.tight_layout()
plt.show()
