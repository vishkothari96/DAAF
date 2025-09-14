import os
import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
from glob import glob
from statistics import mean, stdev

# Settings
vehicle_counts = [50, 100, 150, 200, 250]
algorithms = ['DAAF', 'Distance', 'CPU', 'Random', 'Local']
chunk_size = 30
z_score = 1.96  # For 95% confidence interval

# Metric indices: ACT, AET, ACOT, TCR
metric_names = ['ACT', 'AET', 'ACOT', 'TCR']
metric_indices = [1, 2, 3, 4]

# Initialize result structure
results = {metric: {alg: [] for alg in algorithms} for metric in metric_names}
conf_intervals = {metric: {alg: [] for alg in algorithms} for metric in metric_names}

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
        if i >= len(algorithms):  # Ignore if more chunks than algorithms
            break
        alg = algorithms[i]
        for m_idx, metric in zip(metric_indices, metric_names):
            values = [row[m_idx] for row in chunk]
            avg = mean(values)
            ci = z_score * (stdev(values) / (len(values) ** 0.5))
            results[metric][alg].append(avg)
            conf_intervals[metric][alg].append(ci)

# Plotting
fig, axs = plt.subplots(1, 4, figsize=(9, 3))
axs = axs.flatten()

for idx, metric in enumerate(metric_names):
    ax = axs[idx]
    for alg in algorithms:
        means = results[metric][alg]
        cis = conf_intervals[metric][alg]
        ax.errorbar(vehicle_counts[:len(means)], means, yerr=cis, label=alg, marker='o', capsize=5)
    ax.set_title(metric)
    ax.set_xlabel("Number of Vehicles")
    ax.set_ylabel(f"{metric} (ms)" if metric != "TCR" else "TCR")
    ax.grid(True)
    ax.legend()

plt.suptitle("Performance Comparison with Confidence Intervals")
plt.tight_layout(rect=[0, 0, 1, 0.97])
plt.show()
