import matplotlib.pyplot as plt
import pandas as pd

df = pd.read_csv('evil_func.csv')

plt.title('Evil Function values')
plt.xlabel('x')
plt.ylabel('Evil(x)')
plt.plot(df['x'], df['f_x'], color = 'darkred')
plt.savefig('evil_values.png')

print('Time Average: ', df['time_ms'].mean())
