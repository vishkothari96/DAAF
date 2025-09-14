import numpy as np
import matplotlib.pyplot as plt

# Triangular MF helper
def triangular(x, a, b, c):
    return np.maximum(0, np.minimum((x - a) / (b - a + 1e-8), (c - x) / (c - b + 1e-8)))

# 1) Computing factor (0–1)
x1 = np.linspace(0, 1, 1000)
low = np.piecewise(
    x1,
    [x1 <= 0.6, (x1 > 0.6) & (x1 <= 0.7), x1 > 0.7],
    [1.0, lambda x: 1 - (x - 0.6) / 0.1, 0.0]
)
medium = triangular(x1, 0.6, 0.8, 1.0)
high = triangular(x1, 0.8, 1.0, 1.0)

# 2) Deadline time (0–5 seconds)
x2 = np.linspace(0, 5, 1000)
tight = np.piecewise(
    x2,
    [x2 <= 0.5, (x2 > 0.5) & (x2 <= 1.0), x2 > 1.0],
    [1.0, lambda x: 1 - (x - 0.5) / 0.5, 0.0]
)
moderate = np.piecewise(
    x2,
    [x2 < 0.5, (x2 >= 0.5) & (x2 <= 1.5), (x2 > 1.5) & (x2 <= 2.5), x2 > 2.5],
    [0.0, lambda x: x - 0.5, lambda x: 2.5 - x, 0.0]
)
loose = np.piecewise(
    x2,
    [x2 <= 2.0, (x2 > 2.0) & (x2 <= 3.0), x2 > 3.0],
    [0.0, lambda x: x - 2.0, 1.0]
)

# 3) Link quality factor (reuse low/medium/high)
x3 = x1
low_q, medium_q, high_q = low, medium, high

# 4) Mobility factor (0–1)
x4 = np.linspace(0, 1, 1000)
unstable = triangular(x4, 0.0, 0.0, 0.5)
medium_m = triangular(x4, 0.2, 0.5, 0.8)
stable = triangular(x4, 0.5, 1.0, 1.0)

# Plot setup
fig, axs = plt.subplots(2, 2, figsize=(10, 8), gridspec_kw={'hspace': 0.6})
plt.subplots_adjust(wspace=0.3)

label_fontsize = 16
tick_fontsize = 14
label_fontweight = 'bold'

def style_axis(ax):
    ax.tick_params(axis='both', which='major', labelsize=tick_fontsize)

# Computing Factor
ax = axs[0, 0]
ax.plot(x1, low, 'k', label='Low')
ax.plot(x1, medium, 'r', label='Medium')
ax.plot(x1, high, 'b', label='High')
ax.set_xlabel("Computing Factor", fontsize=label_fontsize, fontweight=label_fontweight)
ax.set_ylabel("Degree", fontsize=label_fontsize, fontweight=label_fontweight)
style_axis(ax)
ax.grid(True, linestyle='--', alpha=0.5)
ax.legend(fontsize=tick_fontsize)

# Link Quality
ax = axs[0, 1]
ax.plot(x3, low_q, 'k', label='Low')
ax.plot(x3, medium_q, 'r', label='Medium')
ax.plot(x3, high_q, 'b', label='High')
ax.set_xlabel("Link Quality Factor", fontsize=label_fontsize, fontweight=label_fontweight)
ax.set_ylabel("Degree", fontsize=label_fontsize, fontweight=label_fontweight)
style_axis(ax)
ax.grid(True, linestyle='--', alpha=0.5)
ax.legend(fontsize=tick_fontsize)

# Deadline Time
ax = axs[1, 0]
ax.plot(x2, tight, 'r', label='Tight')
ax.plot(x2, moderate, 'b', label='Moderate')
ax.plot(x2, loose, 'k', label='Loose')
ax.set_xlabel("Deadline Time (s)", fontsize=label_fontsize, fontweight=label_fontweight)
ax.set_ylabel("Degree", fontsize=label_fontsize, fontweight=label_fontweight)
style_axis(ax)
ax.grid(True, linestyle='--', alpha=0.5)
ax.legend(fontsize=tick_fontsize)

# Mobility Factor with legend on top
ax = axs[1, 1]
ax.plot(x4, unstable, 'k', label='Unstable')
ax.plot(x4, medium_m, 'r', label='Medium')
ax.plot(x4, stable, 'b', label='Stable')
ax.set_xlabel("Mobility Factor", fontsize=label_fontsize, fontweight=label_fontweight)
ax.set_ylabel("Degree", fontsize=label_fontsize, fontweight=label_fontweight)
style_axis(ax)
ax.grid(True, linestyle='--', alpha=0.5)
ax.legend(loc='upper center', fontsize=tick_fontsize, bbox_to_anchor=(0.5, 1.15), ncol=3, frameon=False)

plt.tight_layout()
plt.show()
