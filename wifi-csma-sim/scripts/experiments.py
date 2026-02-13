import csv
import sys
import os

# Adds the root 'wifi-csma-sim' directory to the path
sys.path.append(os.path.abspath(os.path.join(os.path.dirname(__file__), '..')))

try:
    from sim import run 
except ImportError:
    print("Error: 'sim' module not found. Ensure you have compiled the C++ shared library (.so file) in the root directory.")

def main():
    stations_list = [5, 10, 15, 20, 30, 40]
    rate_list = [20, 40, 60, 80]

    # Ensure the 'data' directory exists
    os.makedirs("../data", exist_ok=True)
    output_path = os.path.join("..", "data", "results.csv")

    with open(output_path, "w", newline="") as f:
        writer = csv.writer(f)
        writer.writerow([
            "stations", "rate",
            "success", "drops",
            "collisions",
            "avg_latency", "p95_latency"
        ])

        for s in stations_list:
            for r in rate_list:
                print(f"Running stations={s}, rate={r}")
                res = run(num_stations=s, pkt_rate_pps=r)

                writer.writerow([
                    s, r,
                    res["success"],
                    res["drops"],
                    res["collision_events"],
                    res["avg_latency_ms"],
                    res["p95_latency_ms"]
                ])
    print(f"Simulation complete. Results saved to {output_path}")

if __name__ == "__main__":
    main()