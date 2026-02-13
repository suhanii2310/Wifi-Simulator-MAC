#ifndef SIMULATOR_HPP
#define SIMULATOR_HPP

#include "models.hpp"
#include <vector>
#include <string>

enum class ChannelState
{
    IDLE,
    BUSY
};

class Simulator
{
private:
    uint32_t num_stations;
    uint32_t sim_duration_ms;
    uint32_t tx_duration_ms;
    uint32_t difs_duration_ms;

    std::vector<Station *> stations;
    ChannelState current_state;
    uint32_t busy_until_tick;
    uint32_t current_tick;

    uint32_t collisions;
    uint32_t successes;
    uint32_t drops;
    std::vector<double> latencies;

public:
    Simulator(uint32_t n_stations, uint32_t duration, uint32_t tx_time, uint32_t difs_time = 3);
    ~Simulator();

    void run();
    void report_results(const std::string &filename);

    // --- Added Getter Functions for main.cpp ---
    uint32_t get_successes() const;
    uint32_t get_collisions() const;
    uint32_t get_drops() const;
    double get_avg_latency() const;

private:
    void handle_generation();
};

#endif