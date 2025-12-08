import matplotlib.pyplot as plt

x = []
predicted = []
actual = []

# Read CSV manually without pandas
with open("output.csv", "r") as f:
    next(f)  # skip header
    for line in f:
        parts = line.strip().split(",")
        x.append(float(parts[0]))
        predicted.append(float(parts[1]))
        actual.append(float(parts[2]))

plt.plot(x, predicted, label="Predicted Curve")
plt.scatter(x, actual, color="red", label="Actual Points")

plt.xlabel("X")
plt.ylabel("Y")
plt.title("Predicted vs Actual Graph (No Pandas)")
plt.legend()
plt.grid(True)
plt.show()
