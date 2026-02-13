#ifndef MODELS_HPP
#define MODELS_HPP

#include <vector>
#include <stdint.h> // For fixed-width types like uint32_t

struct Packet
{
    uint32_t id;
    double birth_time;
    uint32_t retries;

    Packet(uint32_t id, double time) : id(id), birth_time(time), retries(0) {}
};

class Station
{
private:
    uint32_t id;
    uint32_t cw_min;
    uint32_t cw_max;
    uint32_t current_cw;
    int32_t backoff_counter;

    // Fixed-size circular buffer for "embedded" memory management
    static const int MAX_QUEUE_SIZE = 128;
    Packet *queue[MAX_QUEUE_SIZE];
    int head;
    int tail;

public:
    Station(uint32_t id, uint32_t cw_min = 16, uint32_t cw_max = 1024);
    ~Station(); // Important for memory cleanup!

    void generate_packet(uint32_t packet_id, double current_time);
    bool has_packets() const;
    void start_backoff();
    void decrement_backoff();
    bool is_ready_to_transmit() const;

    // Protocol logic
    void handle_success();
    void handle_collision();
    Packet *pop_packet();
};

#endif