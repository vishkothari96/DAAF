import numpy as np
import matplotlib.pyplot as plt

# Triangular MF helper
def triangular(x, a, b, c):
    return np.maximum(0, np.minimum((x - a) / (b - a + 1e-8), (c - x) / (c - b + 1e-8)))

# 1) Computing factor (0-1)
x1 = np.linspace(0, 1, 1000)
low = np.piecewise(x1, [x1 <= 0.6, (x1 > 0.6) & (x1 <= 0.7), x1 > 0.7],
                   [1.0, lambda x: 1 - (x - 0.6) / 0.1, 0.0])
medium = triangular(x1, 0.6, 0.8, 1.0)
high = triangular(x1, 0.8, 1.0, 1.0)

# 2) Deadline time (0-5 sec)
x2 = np.linspace(0, 5, 1000)
tight = np.piecewise(x2, [x2 <= 0.5, (x2 > 0.5) & (x2 <= 1.0), x2 > 1.0],
                     [1.0, lambda x: 1 - (x - 0.5) / 0.5, 0.0])
moderate = np.piecewise(x2, [x2 < 0.5,
                             (x2 >= 0.5) & (x2 <= 1.5),
                             (x2 > 1.5) & (x2 <= 2.5), x2 > 2.5],
                        [0.0, lambda x: (x - 0.5), lambda x: (2.5 - x), 0.0])
loose = np.piecewise(x2, [x2 <= 2.0, (x2 > 2.0) & (x2 <= 3.0), x2 > 3.0],
                     [0.0, lambda x: (x - 2.0), 1.0])

# 3) Link quality factor (0-1)
x3 = np.linspace(0, 1, 1000)
low_q = low  # same as computing factor MF
medium_q = medium
high_q = high

# 4) Mobility factor (0-1)
x4 = np.linspace(0, 1, 1000)
unstable = triangular(x4, 0.0, 0.0, 0.5)
medium_m = triangular(x4, 0.2, 0.5, 0.8)
stable = triangular(x4, 0.5, 1.0, 1.0)

# 5) Output MF (VeryBad to Perfect)
x5 = np.linspace(0, 1, 1000)
labels5 = ['VeryBad', 'Bad', 'Unpreferable', 'Acceptable', 'Good', 'Perfect']
centers5 = [0.0, 0.2, 0.4, 0.6, 0.8, 1.0]
colors5 = ['black', 'red', 'blue', 'green', 'purple', 'orange']
mfs5 = []
for i, center in enumerate(centers5):
    if i == 0:
        a, b, c = 0.0, 0.0, 0.2
    elif i == len(centers5) - 1:
        a, b, c = 0.8, 1.0, 1.0
    else:
        a = centers5[i - 1]
        b = center
        c = centers5[i + 1]
    mfs5.append(triangular(x5, a, b, c))

# Plotting
fig, axs = plt.subplots(3, 2, figsize=(12, 12))
plt.subplots_adjust(hspace=0.4, wspace=0.3)

# Row 1, Col 1: Computing Factor
axs[0, 0].plot(x1, low, 'k', label='Low')
axs[0, 0].plot(x1, medium, 'r', label='Medium')
axs[0, 0].plot(x1, high, 'b', label='High')
axs[0, 0].set_title("Computing Factor (0‑1)")
axs[0, 0].set_xlabel("Computing Factor")
axs[0, 0].set_ylabel("Degree")
axs[0, 0].grid(True, linestyle='--', alpha=0.5)
axs[0, 0].legend()

# Row 1, Col 2: Link Quality Factor
axs[0, 1].plot(x3, low_q, 'k', label='Low')
axs[0, 1].plot(x3, medium_q, 'r', label='Medium')
axs[0, 1].plot(x3, high_q, 'b', label='High')
axs[0, 1].set_title("Link Quality Factor (0‑1)")
axs[0, 1].set_xlabel("Link Quality Factor")
axs[0, 1].set_ylabel("Degree")
axs[0, 1].grid(True, linestyle='--', alpha=0.5)
axs[0, 1].legend()

# Row 2, Col 1: Deadline Time
axs[1, 0].plot(x2, tight, 'r', label='Tight')
axs[1, 0].plot(x2, moderate, 'b', label='Moderate')
axs[1, 0].plot(x2, loose, 'k', label='Loose')
axs[1, 0].set_title("Deadline Time (sec)")
axs[1, 0].set_xlabel("Deadline Time (s)")
axs[1, 0].set_ylabel("Degree")
axs[1, 0].grid(True, linestyle='--', alpha=0.5)
axs[1, 0].legend()

# Row 2, Col 2: Mobility Factor
axs[1, 1].plot(x4, unstable, 'k', label='Unstable')
axs[1, 1].plot(x4, medium_m, 'r', label='Medium')
axs[1, 1].plot(x4, stable, 'b', label='Stable')
axs[1, 1].set_title("Mobility Factor (0‑1)")
axs[1, 1].set_xlabel("Mobility Factor")
axs[1, 1].set_ylabel("Degree")
axs[1, 1].grid(True, linestyle='--', alpha=0.5)
axs[1, 1].legend()

# Row 3 spanning both cols: Output membership
for y, lab, col in zip(mfs5, labels5, colors5):
    axs[2, 0].plot(x5, y, label=lab, color=col)
axs[2, 0].set_title("Output Membership Functions")
axs[2, 0].set_xlabel("Output Degree (0‑1)")
axs[2, 0].set_ylabel("Degree")
axs[2, 0].grid(True, linestyle='--', alpha=0.5)
axs[2, 0].legend(loc='upper center', ncol=3, bbox_to_anchor=(0.5, -0.2))
# Hide the empty subplot at [2,1]
axs[2, 1].axis('off')

plt.tight_layout()
plt.show()
