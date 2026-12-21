import matplotlib.pyplot as plt
import numpy as np

data = np.loadtxt("../run/output_evo")

t = [] # the timestamps
h = [] # the healthy walkers
s = [] # the sick walkers and
i = [] # the immune walkers

# Saving the variables' data to their own lists
for item in data:
    t.append(item[0])
    h.append(item[1])
    s.append(item[2])
    i.append(item[3])

# Plotting all the healthstates into the same graph
fig, ax = plt.subplots()

ax.plot(t, h, label="healthy")
ax.plot(t, s, label="sick")
ax.plot(t, i, label="immune")

# Naming the axes and the graph
ax.set_xlabel("days")
ax.set_ylabel("walkers")
ax.set_title("Evolution of the epidemic over the month")
ax.legend()

plt.show()