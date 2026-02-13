#include "models.hpp"
#include <random>

// Constructor: Initializes the station and the fixed-size queue
Station::Station(uint32_t id, uint32_t cw_min, uint32_t cw_max)
    : id(id), cw_min(cw_min), cw_max(cw_max), current_cw(cw_min),
      backoff_counter(-1), head(0), tail(0)
{
    // Initialize queue with nullptrs to avoid garbage memory
    for (int i = 0; i < MAX_QUEUE_SIZE; ++i)
    {
        queue[i] = nullptr;
    }
}

// Destructor: Cleans up any remaining packets in the queue to prevent memory leaks
Station::~Station()
{
    while (has_packets())
    {
        delete pop_packet();
    }
}

void Station::generate_packet(uint32_t packet_id, double current_time)
{
    // Circular Buffer Logic: Check if the queue is full
    if ((tail + 1) % MAX_QUEUE_SIZE != head)
    {
        queue[tail] = new Packet(packet_id, current_time);
        tail = (tail + 1) % MAX_QUEUE_SIZE;
    }
    // In a real modem, we would record a "Buffer Overflow" metric here
}

bool Station::has_packets() const
{
    return head != tail;
}

void Station::start_backoff()
{
    // Standard Wi-Fi logic: Pick a random number in [0, current_cw - 1]
    if (backoff_counter < 0 && has_packets())
    {
        backoff_counter = rand() % current_cw;
    }
}

void Station::decrement_backoff()
{
    if (backoff_counter > 0)
    {
        backoff_counter--;
    }
}

bool Station::is_ready_to_transmit() const
{
    return (backoff_counter == 0 && has_packets());
}

void Station::handle_success()
{
    // On success, Wi-Fi resets the contention window to the minimum
    current_cw = cw_min;
    backoff_counter = -1; // Reset so next packet picks a new backoff
}

void Station::handle_collision()
{
    // Binary Exponential Backoff: Double the window, but don't exceed max
    current_cw = std::min(current_cw * 2, cw_max);
    backoff_counter = -1; // Must pick a new, larger backoff range
}

Packet *Station::pop_packet()
{
    if (!has_packets())
        return nullptr;
    Packet *p = queue[head];
    queue[head] = nullptr;
    head = (head + 1) % MAX_QUEUE_SIZE;
    return p;
}