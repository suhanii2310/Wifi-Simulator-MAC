import pandas as pd
import matplotlib.pyplot as plt
import os

# Update the path to look inside the 'data' folder
# Using os.path.join makes it work across different operating systems
file_path = os.path.join("data", "results.csv")

try:
    df = pd.read_csv(file_path)

    for rate in df["rate"].unique():
        subset = df[df["rate"] == rate]
        plt.plot(subset["stations"], subset["collisions"], label=f"rate={rate}")

    plt.xlabel("Number of Stations")
    plt.ylabel("Collision Events")
    plt.title("Wi-Fi Collision Rate vs Stations")
    plt.legend()
    plt.grid(True) # Added grid for better readability of curves
    plt.show()

except FileNotFoundError:
    print(f"Error: Could not find '{file_path}'. Ensure you are running the script from the project root.")