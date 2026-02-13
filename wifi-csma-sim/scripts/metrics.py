import statistics

class Metrics:
    def __init__(self):
        self.success_latencies = []
        self.success_count = 0
        self.drop_count = 0
        self.collision_events = 0

    def on_success(self, pkt, now_ms: int):
        self.success_count += 1
        self.success_latencies.append(now_ms - pkt.created_ms)

    def on_drop(self, pkt, now_ms: int):
        self.drop_count += 1

    def on_collision(self, k: int, now_ms: int):
        self.collision_events += 1

    def summary(self):
        avg_lat = statistics.mean(self.success_latencies) if self.success_latencies else None
        p95 = None
        if len(self.success_latencies) >= 20:
            p95 = statistics.quantiles(self.success_latencies, n=20)[18]

        return {
            "success": self.success_count,
            "drops": self.drop_count,
            "collision_events": self.collision_events,
            "avg_latency_ms": avg_lat,
            "p95_latency_ms": p95
        }