import numpy as np
import matplotlib.pyplot as plt

def triangular(x, a, b, c):
    return np.maximum(0, np.minimum((x - a) / (b - a + 1e-8), (c - x) / (c - b + 1e-8)))

x = np.linspace(0, 1, 1000)
labels = ['VeryBad', 'Bad', 'Unpreferable', 'Acceptable', 'Good', 'Perfect']
colors = ['black', 'red', 'blue', 'green', 'purple', 'orange']
centers = [0.0, 0.2, 0.4, 0.6, 0.8, 1.0]

plt.figure(figsize=(8, 4))

for i in range(len(centers)):
    if i == 0:
        a, b, c = 0.0, 0.0, 0.2
    elif i == len(centers) - 1:
        a, b, c = 0.8, 1.0, 1.0
    else:
        a = centers[i - 1]
        b = centers[i]
        c = centers[i + 1]
    y = triangular(x, a, b, c)
    plt.plot(x, y, label=labels[i], color=colors[i])

plt.xlabel("Output membership", fontsize=24, fontweight='bold')
plt.ylabel("Degree",            fontsize=24, fontweight='bold')

# Increase tick label size
plt.xticks(
    np.linspace(0, 1, 6),
    [f"{t:.1f}" for t in np.linspace(0, 1, 6)],
    fontsize=16
)
plt.yticks(np.linspace(0, 1, 6), fontsize=16)

plt.grid(True, linestyle='--', alpha=0.5)
plt.legend(
    loc='upper center',
    bbox_to_anchor=(0.5, 1.15),
    ncol=6,
    frameon=False,
    fontsize=14
)

plt.tight_layout()
plt.show()
