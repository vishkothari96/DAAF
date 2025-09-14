import os
import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
from statistics import mean, stdev

# Settings
vehicle_counts = [50, 100, 150, 200, 250]
algorithms = ['Static-Fuzzy', 'DAAF', 'Distance', 'CPU', 'Random', 'Local']
chunk_size = 30
z_score = 1.96  # For 95% confidence interval

# Metric indices: ACT, AET, ACOT, TCR (we'll reorder below)
all_metric_names = ['ACT', 'AET', 'ACOT', 'TCR']
all_metric_indices = [1, 2, 3, 4]

# Reordered metrics
ordered_metrics = ['ACT', 'ACOT', 'AET', 'TCR']
ordered_indices = [1, 3, 2, 4]  # Corresponding indices

# Initialize result structure
results = {metric: {alg: [] for alg in algorithms} for metric in ordered_metrics}
conf_intervals = {metric: {alg: [] for alg in algorithms} for metric in ordered_metrics}

# Process files
for veh in vehicle_counts:
    file_path = f'{veh}veh_kpis.csv'
    if not os.path.exists(file_path):
        continue

    with open(file_path, 'r') as f:
        next(f)
        next(f)
        data = [list(map(float, line.strip().split(',')[:5])) for line in f if len(line.strip().split(',')) >= 5]

    chunks = [data[i:i+chunk_size] for i in range(0, len(data), chunk_size)]

    for i, chunk in enumerate(chunks):
        if i >= len(algorithms):
            break
        alg = algorithms[i]
        for m_idx, metric in zip(ordered_indices, ordered_metrics):
            values = [row[m_idx] for row in chunk]
            avg = mean(values)
            ci = z_score * (stdev(values) / (len(values) ** 0.5))
            results[metric][alg].append(avg)
            conf_intervals[metric][alg].append(ci)

# Plotting
fig, axs = plt.subplots(1, 4, figsize=(18, 4))
plt.subplots_adjust(wspace=0.6)

axs = axs.flatten()
labels = ['(a)', '(b)', '(c)', '(d)']

for idx, (ax, metric, label) in enumerate(zip(axs, ordered_metrics, labels)):
    for alg in algorithms:
        means = results[metric][alg]
        cis = conf_intervals[metric][alg]
        ax.errorbar(vehicle_counts[:len(means)], means, yerr=cis, label=alg, marker='o', capsize=5)

    ax.set_xlabel("Number of Vehicles", fontsize=10, fontweight='bold')
    ax.set_ylabel(f"{metric} (ms)" if metric != "TCR" else "TCR", fontsize=10, fontweight='bold')
    ax.grid(True)
    ax.tick_params(axis='both', labelsize=9)

    # Subfigure label below plot
    ax.text(0.5, -0.28, label, transform=ax.transAxes,
            fontsize=11, fontweight='bold', ha='center', va='center')

    # Reposition 4th subplot legend to avoid overlap
    if idx == 3:
        ax.legend(fontsize=8, loc='upper left', bbox_to_anchor=(0, 1))
    else:
        ax.legend(fontsize=8, loc='best')

# Final layout and save
plt.tight_layout(rect=[0, 0, 1, 1])
plt.savefig("comparison_plot.pdf", bbox_inches='tight')
plt.show()
