from collections import defaultdict
import matplotlib.pyplot as plt
import pandas as pd
import math

fig_sum, ax_sum = plt.subplots()
fig_rt, ax_rt = plt.subplots()

def plot_tern():
    global fig_sum
    global ax_sum
    global fig_rt
    global ax_rt

    df = pd.read_csv('test_data_tern.csv');
    fig, ax = plt.subplots()

    by_eps = defaultdict(list);

    for _, row in df.iterrows():
        by_eps[row['eps']].append((row['b'] - row['a'], row['iterations'], row['func_evaluations']))

    first = True

    for eps, sample_list in by_eps.items():
        x = []
        y = []
        y_log = []
        y_rt = []
        for sample in sample_list:
            x.append(sample[0])
            y.append(sample[1])
            y_log.append(math.log(sample[0] / eps, 1.5));
            y_rt.append(sample[2])
        ax.plot(x, y_log, color='dimgray', zorder=0);
        ax.scatter(x, y, label = f'e = {eps}', zorder=10);
        ax.legend(loc = 'lower right')
        if first:
            first = False
            ax_sum.plot(x, y_log, color='dimgray', zorder=0);
            ax_sum.scatter(x, y, color='red', label = 'Ternary', zorder=10);
            ax_rt.plot(x, y_log, color='purple', label = 'Ternary iterations', zorder=0);
            ax_rt.scatter(x, y_rt, color='purple', label = 'Ternary', zorder=10);

    ax.set_title('Ternary Search iterations per length and error bound')
    ax.set_xlabel('Initial search bounds (b-a)')
    ax.set_ylabel('Iterations')
    ax.grid()
    fig.savefig('tern_plot.png')
    plt.close(fig)

def plot_golden():
    global fig_sum
    global ax_sum
    global fig_rt
    global ax_rt

    df = pd.read_csv('test_data_golden.csv');
    fig, ax = plt.subplots()

    by_eps = defaultdict(list);

    for _, row in df.iterrows():
        by_eps[row['eps']].append((row['b'] - row['a'], row['iterations'], row['func_evaluations']))

    first = True

    for eps, sample_list in by_eps.items():
        x = []
        y = []
        y_log = []
        y_rt = []
        for sample in sample_list:
            x.append(sample[0])
            y.append(sample[1])
            y_log.append(math.log(sample[0] / eps, 1.618));
            y_rt.append(sample[2])
        ax.plot(x, y_log, color='dimgray', zorder=0);
        ax.scatter(x, y, label = f'e = {eps}', zorder=10);
        ax.legend(loc = 'lower right')
        if first:
            first = False
            ax_sum.plot(x, y_log, color='dimgray', zorder=0);
            ax_sum.scatter(x, y, color='green', label = f'Golden-Segment', zorder=10);
            ax_rt.plot(x, y_log, color='blue', label = 'Golden-Segment iterations', zorder=0);
            ax_rt.scatter(x, y_rt, color='blue', label = 'Golden-Segment', zorder=10);

    ax.set_title('Golden-Segment Search iterations per length and error bound')
    ax.set_xlabel('Initial search bounds (b-a)')
    ax.set_ylabel('Iterations')
    ax.grid()
    fig.savefig('golden_plot.png')
    plt.close(fig)

plot_tern()
plot_golden()

ax_sum.set_title('Iterations: Ternary vs Golden-Segment Search (e = 0.1)')
ax_sum.set_xlabel('Initial search bounds (b-a)')
ax_sum.set_ylabel('Iterations')
ax_sum.legend(loc = 'lower right')
ax_sum.grid()
fig_sum.savefig('comp_plot.png')

ax_rt.set_title('Function evaluations: Ternary vs Golden-Segment Search (e = 0.1)')
ax_rt.set_xlabel('Initial search bounds (b-a)')
ax_rt.set_ylabel('Number of function evaluations')
ax_rt.legend(loc = 'lower right')
ax_rt.grid()
fig_rt.savefig('func_plot.png')
