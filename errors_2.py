import matplotlib.pyplot as plt

def load_data(path):
    it = []
    resid = []
    with open(path) as f:
        for line in f:
            if line.startswith("#"):
                continue
            parts = line.split()
            if len(parts) < 2:
                continue
            it.append(int(parts[0]))
            resid.append(float(parts[1]))
    return it, resid

sizes = [5, 10, 50]

plt.figure(figsize=(10,6))

for n in sizes:
    it, resid = load_data(f"./examples/2/n_{n}_data.txt")
    plt.plot(it, resid, label=f"n={n}")

plt.yscale("log")
plt.xlabel("K")
plt.ylabel("||Ax-b||")
plt.legend()
plt.grid(True)
plt.show()
