#include "simulator.hpp"
#include <iostream>
#include <algorithm>
#include <fstream>
#include <numeric> // Required for std::accumulate

Simulator::Simulator(uint32_t n_stations, uint32_t duration, uint32_t tx_time, uint32_t difs_time)
    : num_stations(n_stations), sim_duration_ms(duration), tx_duration_ms(tx_time),
      difs_duration_ms(difs_time), current_state(ChannelState::IDLE),
      busy_until_tick(0), current_tick(0), collisions(0), successes(0), drops(0)
{
    for (uint32_t i = 0; i < num_stations; ++i)
    {
        stations.push_back(new Station(i));
    }
}

Simulator::~Simulator()
{
    for (auto s : stations)
    {
        delete s;
    }
}

void Simulator::run()
{
    for (current_tick = 0; current_tick < sim_duration_ms; ++current_tick)
    {
        // 1. Packet Generation
        handle_generation();

        // 2. Channel State Management
        if (current_tick >= busy_until_tick)
        {
            current_state = ChannelState::IDLE;
        }

        // 3. The MAC Logic (Carrier Sense Multiple Access)
        if (current_state == ChannelState::IDLE)
        {
            std::vector<Station *> contenders;

            for (auto s : stations)
            {
                if (s->has_packets())
                {
                    s->start_backoff();
                    s->decrement_backoff();

                    if (s->is_ready_to_transmit())
                    {
                        contenders.push_back(s);
                    }
                }
            }

            // 4. Resolve Contention (Success vs. Collision)
            if (contenders.size() == 1)
            {
                successes++;
                Packet *p = contenders[0]->pop_packet();
                latencies.push_back(current_tick - p->birth_time);
                delete p;

                contenders[0]->handle_success();
                busy_until_tick = current_tick + tx_duration_ms;
                current_state = ChannelState::BUSY;
            }
            else if (contenders.size() > 1)
            {
                collisions++;
                for (auto s : contenders)
                {
                    s->handle_collision();
                }
                busy_until_tick = current_tick + tx_duration_ms;
                current_state = ChannelState::BUSY;
            }
        }
    }
}

void Simulator::handle_generation()
{
    for (auto s : stations)
    {
        // Simple 10% probability check per tick
        if ((rand() % 100) < 10)
        {
            static uint32_t packet_id_counter = 0;
            s->generate_packet(packet_id_counter++, current_tick);
        }
    }
}

// These "Getter" functions allow main.cpp to access the results
uint32_t Simulator::get_successes() const { return successes; }
uint32_t Simulator::get_collisions() const { return collisions; }
uint32_t Simulator::get_drops() const { return drops; }

double Simulator::get_avg_latency() const
{
    if (latencies.empty())
        return 0;
    double sum = std::accumulate(latencies.begin(), latencies.end(), 0.0);
    return sum / latencies.size();
}

void Simulator::report_results(const std::string &filename)
{
    // Use std::ios::app to avoid overwriting the file during loops in main.cpp
    std::ofstream file(filename, std::ios::app);
    if (!file.is_open())
        return;

    double avg_lat = get_avg_latency();

    // Output a single line of data for the current configuration
    file << num_stations << ",50," << successes << "," << drops << ","
         << collisions << "," << avg_lat << ",0\n";

    file.close();
}