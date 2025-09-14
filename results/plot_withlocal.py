import matplotlib.pyplot as plt
import numpy as np

# Data setup
packet_sizes = ['64KB', '128KB', '256KB', '512KB', '1024KB']
algorithms = ['Fuzzy', 'Distance', 'CPU', 'Random', 'Local']

# Metric data [ACT, AET, ACOT, TCR]
data = {
    'Fuzzy': {
        'ACT': [102.59, 213.92, 408.55, 726.51, 1341.22],
        'AET': [20.6, 44.86, 147.38, 236.53, 368.38],
        'ACOT': [73.7, 155.45, 255.43, 474.92, 368.38],
        'TCR': [0.82, 0.69, 0.66, 0.876, 0.66]
    },
    'Distance': {
        'ACT': [106.78, 227.1, 365.78, 727, 1352.82],
        'AET': [25.14, 59.97, 90.85, 244.04, 414.07],
        'ACOT': [72.5, 151.87, 266.48, 462.51, 928.47],
        'TCR': [0.91, 0.86, 0.79, 0.96, 0.83]
    },
    'CPU': {
        'ACT': [98.81, 200.32, 393.84, 644.34, 1632.73],
        'AET': [24.91, 38.25, 94.39, 130.01, 767.33],
        'ACOT': [71.65, 154.04, 247.04, 472.97, 842.95],
        'TCR': [0.77, 0.73, 0.43, 0.77, 0.46]
    },
    'Random': {
        'ACT': [106.71, 224.13, 376.94, 770.12, 1375.77],
        'AET': [28.68, 65.97, 105.42, 292.97, 387.52],
        'ACOT': [71.68, 148.63, 264.07, 456.17, 943.78],
        'TCR': [0.66, 0.64, 0.56, 0.75, 0.58]
    },
    'Local': {
        'ACT': [327.68, 655.36, 1310.72, 2621.44, 5242.88],
        'AET': [327.68, 655.36, 1310.72, 2621.44, 5242.88],
        'ACOT': [0, 0, 0, 0, 0],
        'TCR': [1, 1, 1, 1, 1]
    }
}

# Create figure with 4 subplots
fig, axs = plt.subplots(2, 2, figsize=(20, 15))
fig.suptitle('Algorithm Performance Comparison (10 Tasks)', fontsize=16)

# Plot configuration
metrics = ['ACT (ms)', 'AET (ms)', 'ACOT (ms)', 'TCR']
colors = ['#1f77b4', '#ff7f0e', '#2ca02c', '#d62728', '#9467bd']
x = np.arange(len(packet_sizes))

# Plot each metric
for i, metric in enumerate(['ACT', 'AET', 'ACOT', 'TCR']):
    ax = axs[i//2, i%2]
    for j, algorithm in enumerate(algorithms):
        ax.plot(packet_sizes, data[algorithm][metric], 
                marker='o', color=colors[j], label=algorithm)
    
    ax.set_title(metric)
    ax.set_xlabel('Packet Size')
    ax.set_ylabel(metrics[i])
    ax.grid(True)
    
    # Special handling for TCR's y-axis
    if metric == 'TCR':
        ax.set_ylim(0, 1.1)
        
    # Add legend to first subplot only
    if i == 0:
        ax.legend(loc='upper left', bbox_to_anchor=(1, 1))

plt.tight_layout()
plt.subplots_adjust(top=0.9, hspace=0.3, wspace=0.3)
plt.show()

