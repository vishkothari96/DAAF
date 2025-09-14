import matplotlib.pyplot as plt

vehicles = [50, 100, 150, 200, 250]
packet_sizes = ['512KB']
metrics = ['ACT', 'AET', 'ACOT', 'TCR']
algorithms = ['Fuzzy', 'Distance', 'CPU', 'Random', 'Local']
colors = ['#1f77b4', '#ff7f0e', '#2ca02c', '#d62728', '#9467bd']

data = {
    'Fuzzy': {
        '512KB': {
            'ACT': [993.1, 658.66, 677.55, 777.39, 682.49],
            'AET': [581.65, 158.4, 182.61, 301.23, 183.29],
            'ACOT': [394.15, 476.42, 476.23, 453, 477.4],
            'TCR': [0.83, 0.86, 0.92, 0.88, 0.87]
        }
    },
    'Distance': {
        '512KB': {
            'ACT': [925.65, 811.87, 668.01, 682.38, 691.19],
            'AET': [495.14, 353.26, 169.18, 183.98, 197.15],
            'ACOT': [410.4, 439.08, 474.53, 472.32, 471.71],
            'TCR': [0.96, 0.9, 0.99, 0.98, 0.99]
        }
    },
    'CPU': {
        '512KB': {
            'ACT': [1051.65, 713.91, 711.65, 701.18, 670.74],
            'AET': [643.13, 210.81, 206.78, 192.84, 153.22],
            'ACOT': [379.14, 462.46, 464.99, 468.23, 476.54],
            'TCR': [0.7, 0.7, 0.64, 0.73, 0.75]
        }
    },
    'Random': {
        '512KB': {
            'ACT': [1115.07, 804.83, 689.46, 722.69, 727.63],
            'AET': [731.37, 342.3, 194.88, 233.47, 238.42],
            'ACOT': [364.65, 441.44, 472.2, 466.52, 466.25],
            'TCR': [0.69, 0.73, 0.71, 0.74, 0.71]
            }
    },
    'Local': {
        '512KB': {
            'ACT': [2621.44]*5,
            'AET': [2621.44]*5,
            'ACOT': [0]*5,
            'TCR': [1]*5
        }
    }
}

for pkt_size in packet_sizes:
    fig, axs = plt.subplots(2, 2, figsize=(20, 15))
    fig.suptitle(f'Performance Comparison ({pkt_size} Packet Size)', fontsize=16)
    
    for metric_idx, metric in enumerate(metrics):
        ax = axs[metric_idx//2, metric_idx%2]
        
        for algo_idx, algorithm in enumerate(algorithms):
            ax.plot(vehicles, data[algorithm][pkt_size][metric],
                    marker='o', color=colors[algo_idx], label=algorithm)
        
        ax.set_title(metric)
        ax.set_xlabel('Number of Vehicles')
        ax.set_ylabel(f'{metric} (ms)' if metric != 'TCR' else 'TCR')
        ax.grid(True)
        
        if metric == 'TCR':
            ax.set_ylim(0, 1.1)
        
        if metric_idx == 0:
            ax.legend(loc='upper left', bbox_to_anchor=(1, 1))

    plt.tight_layout()
    plt.subplots_adjust(top=0.9, hspace=0.3, wspace=0.3)
    plt.show()
