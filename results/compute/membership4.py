import numpy as np
import matplotlib.pyplot as plt

def triangular(x, a, b, c):
    return np.maximum(0, np.minimum((x - a)/(b - a + 1e-8), (c - x)/(c - b + 1e-8)))

# Inputs
x = np.linspace(0, 1, 1000)
x2 = np.linspace(0, 5, 1000)

# Memberships
low = np.piecewise(x, [x <= 0.6, (x > 0.6) & (x <= 0.7), x > 0.7], [1.0, lambda x: 1 - (x - 0.6)/0.1, 0.0])
medium = triangular(x, 0.6, 0.8, 1.0)
high = triangular(x, 0.8, 1.0, 1.0)

tight = np.piecewise(x2, [x2 <= 0.5, (x2 > 0.5) & (x2 <= 1.0), x2 > 1.0], [1.0, lambda x: 1 - (x - 0.5)/0.5, 0.0])
moderate = np.piecewise(x2, [x2 < 0.5, (x2 >= 0.5) & (x2 <= 1.5), (x2 > 1.5) & (x2 <= 2.5), x2 > 2.5],
                        [0.0, lambda x: x - 0.5, lambda x: 2.5 - x, 0.0])
loose = np.piecewise(x2, [x2 <= 2.0, (x2 > 2.0) & (x2 <= 3.0), x2 > 3.0],
                     [0.0, lambda x: x - 2.0, 1.0])

unstable = triangular(x, 0.0, 0.0, 0.5)
medium_m = triangular(x, 0.2, 0.5, 0.8)
stable = triangular(x, 0.5, 1.0, 1.0)

# Output membership
labels = ['VeryBad', 'Bad', 'Unpreferable', 'Acceptable', 'Good', 'Perfect']
colors = ['black', 'red', 'blue', 'green', 'purple', 'orange']
centers = [0.0, 0.2, 0.4, 0.6, 0.8, 1.0]

fig, axs = plt.subplots(3, 2, figsize=(12, 12), gridspec_kw={'hspace': 0.8, 'wspace': 0.3})
subplot_labels = ['(a)', '(b)', '(c)', '(d)', '(e)']

# (a) Computing Factor
axs[0, 0].plot(x, low, 'k', label='Low')
axs[0, 0].plot(x, medium, 'r', label='Medium')
axs[0, 0].plot(x, high, 'b', label='High')
axs[0, 0].set_xlabel("Computing Factor", fontsize=14, weight='bold')
axs[0, 0].set_ylabel("Degree", fontsize=14, weight='bold')
axs[0, 0].legend()
axs[0, 0].text(0.5, -0.25, subplot_labels[0], transform=axs[0, 0].transAxes, ha='center')

# (b) Link Quality
axs[0, 1].plot(x, low, 'k', label='Low')
axs[0, 1].plot(x, medium, 'r', label='Medium')
axs[0, 1].plot(x, high, 'b', label='High')
axs[0, 1].set_xlabel("Link Quality Factor", fontsize=14, weight='bold')
axs[0, 1].set_ylabel("Degree", fontsize=14, weight='bold')
axs[0, 1].legend()
axs[0, 1].text(0.5, -0.25, subplot_labels[1], transform=axs[0, 1].transAxes, ha='center')

# (c) Deadline
axs[1, 0].plot(x2, tight, 'r', label='Tight')
axs[1, 0].plot(x2, moderate, 'b', label='Moderate')
axs[1, 0].plot(x2, loose, 'k', label='Loose')
axs[1, 0].set_xlabel("Deadline Time (s)", fontsize=14, weight='bold')
axs[1, 0].set_ylabel("Degree", fontsize=14, weight='bold')
axs[1, 0].legend()
axs[1, 0].text(0.5, -0.25, subplot_labels[2], transform=axs[1, 0].transAxes, ha='center')

# (d) Mobility
axs[1, 1].plot(x, unstable, 'k', label='Unstable')
axs[1, 1].plot(x, medium_m, 'r', label='Medium')
axs[1, 1].plot(x, stable, 'b', label='Stable')
axs[1, 1].set_xlabel("Mobility Factor", fontsize=14, weight='bold')
axs[1, 1].set_ylabel("Degree", fontsize=14, weight='bold')
axs[1, 1].legend(loc='upper center', bbox_to_anchor=(0.5, 1.15), ncol=3, frameon=False)
axs[1, 1].text(0.5, -0.25, subplot_labels[3], transform=axs[1, 1].transAxes, ha='center')

# (e) Output Membership (centered in row 3)
fig.delaxes(axs[2, 1])
ax = axs[2, 0]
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
    ax.plot(x, y, label=labels[i], color=colors[i])
ax.set_xlabel("Output Membership", fontsize=14, weight='bold')
ax.set_ylabel("Degree", fontsize=14, weight='bold')
ax.legend(loc='upper center', bbox_to_anchor=(0.5, 1.15), ncol=6, frameon=False)
ax.text(0.5, -0.25, subplot_labels[4], transform=ax.transAxes, ha='center')

plt.tight_layout()
plt.show()
