import numpy as np
import matplotlib.pyplot as plt

# Final correction:
# - Tight: flat from 0 to 0.5, then linearly drops to 0 at 1.0
# - Moderate: triangle from 0.5 to 2.5, peak at 1.5
# - Loose: rises from 2.0 to 3.0, then flat at 1.0

x = np.linspace(0, 5, 1000)

tight = np.piecewise(
    x,
    [x <= 0.5, (x > 0.5) & (x <= 1.0), x > 1.0],
    [1.0,
     lambda x: 1 - (x - 0.5) / 0.5,
     0.0]
)

moderate = np.piecewise(
    x,
    [x < 0.5, (x >= 0.5) & (x <= 1.5), (x > 1.5) & (x <= 2.5), x > 2.5],
    [0.0,
     lambda x: (x - 0.5),
     lambda x: (2.5 - x),
     0.0]
)

loose = np.piecewise(
    x,
    [x <= 2.0, (x > 2.0) & (x <= 3.0), x > 3.0],
    [0.0,
     lambda x: (x - 2.0),
     1.0]
)

# Plotting
plt.figure(figsize=(8, 5))
plt.plot(x, tight, label="Tight", color="red")
plt.plot(x, moderate, label="Moderate", color="blue")
plt.plot(x, loose, label="Loose", color="black")

plt.xlabel("Deadline (in sec)", fontsize=24, fontweight='bold')
plt.ylabel("Degree", fontsize=24, fontweight='bold')

# Increase tick label size
plt.xticks(np.arange(0, 6, 1), fontsize=14)
plt.yticks(np.linspace(0, 1, 6), fontsize=14)

plt.grid(True, linestyle='--', alpha=0.5)
plt.legend(
    loc='upper center',
    bbox_to_anchor=(0.5, 1.15),
    ncol=3,
    frameon=False,
    fontsize=12
)

plt.tight_layout()
plt.show()
