# **Wireless MAC Protocol Simulator (C++ & Python)**

## **The Problem: Network Chaos**

When multiple devices share a single wireless frequency, they can’t all talk at once. If two devices transmit simultaneously, the signals overlap and become unreadable noise—a **collision**. Without an "orchestrator," a busy network would spend more time colliding than actually sending data.

I built this high-performance **CSMA/CA simulator** in C++ to model how 802.11 (Wi-Fi) manages this chaos.

---

## **The Solution: Intelligent Contention**

### **1. Carrier Sensing (The "Listen Before You Talk" Rule)**

Before any station sends a packet, it checks the energy level on the channel. If it senses another device is talking, it waits. This is the first line of defense against collisions.

### **2. Binary Exponential Backoff (The "Random Reset")**

Even with carrier sensing, two devices might "listen," hear silence, and start talking at the exact same millisecond.

- **The Collision:** My logic detects this overlap immediately.
- **The Backoff:** Instead of trying again right away (which would just cause another collision), each device picks a **random wait time** from a "Contention Window".
- **The Exponential Growth:** If they collide again, the window doubles. By exponentially increasing the possible wait time, the code "spreads out" the devices, giving the network breathing room to clear the queue.

### **The Simple Explanation**

"Think of it like a polite conversation. Before a device talks, it 'listens' to see if anyone else is speaking. If two devices start talking at the exact same time, a collision happens. To fix this, my code triggers Binary Exponential Backoff—it basically tells both devices to stop, wait for a random amount of time, and try again. If they collide again, the wait time doubles. This 'spacing out' is what keeps the network from crashing."

---

## **The Hardware Detail: Why Circular Buffers?**

In many software projects, developers use dynamic lists that grow forever. However, on **resource-constrained hardware** (like AR/VR headsets), you cannot have unpredictable memory usage.

- **Fixed-Size Design:** I utilized **fixed-size circular buffers** for packet queuing to ensure **deterministic memory usage**.
- **Predictable Performance:** This ensures the memory footprint is constant ($O(1)$ time complexity), preventing "memory spikes" that could crash an embedded system during high traffic.
- **Realistic Constraints:** On actual hardware, you can't have memory that grows and shrinks randomly. Making the system's memory usage predictable is essential for resource-limited devices.

---

## **Verification & Results**

I architected a Python-based pipeline to stress-test the C++ engine. By simulating up to 40 stations competing for the same channel, I verified that my logic could handle extreme density:

- **Throughput Stability:** Handled ~6,500 successful packets consistently during high-density stress tests.
- **Reliability:** The system achieved a **98%+ packet delivery success rate**, proving the efficiency of the backoff timing.

---

## **How to Run**

1.  **Build the Engine:** ```bash
    make

    ```

    ```

2.  **Run Simulation Experiments:**
    ```bash
    python3 scripts/experiments.py
    ```
3.  **Visualize Results:**
    ```bash
    python3 scripts/plot_results.py
    ```
