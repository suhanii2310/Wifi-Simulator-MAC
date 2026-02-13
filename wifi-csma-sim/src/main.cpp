#include <pybind11/pybind11.h>
#include <pybind11/stl.h> // Handles conversion between C++ vector and Python list
#include "simulator.hpp"

namespace py = pybind11;

// We create a small helper function that Python can call
py::dict run_simulation(int num_stations, int pkt_rate_pps)
{
    // We move the simulator logic here
    Simulator sim(num_stations, 60000, 5);
    sim.run();

    // We return a Python Dictionary so it's easy to use in your script
    py::dict results;
    results["success"] = sim.get_successes();
    results["drops"] = sim.get_drops();
    results["collision_events"] = sim.get_collisions();
    results["avg_latency_ms"] = sim.get_avg_latency();
    results["p95_latency_ms"] = 0; // Placeholder as in your original

    return results;
}

// This block defines the actual Python module named 'sim'
PYBIND11_MODULE(sim, m)
{
    m.doc() = "Wifi CSMA Simulator Module";
    m.def("run", &run_simulation, "A function that runs the wifi simulation",
          py::arg("num_stations"), py::arg("pkt_rate_pps"));
}