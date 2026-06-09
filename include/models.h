#pragma once

#include <string>
#include <vector>
#include <chrono>

namespace tracer {

struct TensorStats {
    std::vector<int> shape;
    std::string dtype;
    float sparsity_rate;
    float max_val;
    float mean_val;
};

struct Packet {
    int id;
    std::string timestamp; 
    std::string layer_type;
    std::string compute_device;
    double latency_ms;
    TensorStats stats;
};

struct AnomalyRecord {
    std::string timestamp;
    std::string message;
};

// Represents a node in the Model Topology Tree
struct TopologyNode {
    std::string name;
    std::string type;
    std::vector<TopologyNode> children;
    bool is_active_target = false;
    bool expanded = false; 
};

// Application state shared between threads and TUI panes
struct AppState {
    TopologyNode topology;
    int current_attention_head = 0;
    // We will populate this from the mock generator
};

} // namespace tracer
