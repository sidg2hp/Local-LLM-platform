#include <iostream>
#include <thread>
#include <chrono>
#include <iomanip>
#include <sstream>

#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>

#include "models.h"
#include "ring_buffer.h"
#include "panes.h"

using namespace ftxui;
using namespace tracer;

namespace tracer {
    RingBuffer<Packet> packet_buffer(100);
    RingBuffer<AnomalyRecord> anomaly_buffer(50);
    AppState app_state;
}

std::string getCurrentTime() {
    auto now = std::chrono::system_clock::now();
    auto in_time_t = std::chrono::system_clock::to_time_t(now);
    std::stringstream ss;
    ss << std::put_time(std::localtime(&in_time_t), "%H:%M:%S");
    return ss.str();
}

void MockDataGenerator() {
    int id = 100;
    while(true) {
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        Packet p;
        p.id = id++;
        p.timestamp = getCurrentTime();
        
        int type = rand() % 3;
        if(type == 0) p.layer_type = "Attn (Self)";
        else if(type == 1) p.layer_type = "MLP (SwiGLU)";
        else p.layer_type = "LayerNorm";

        p.compute_device = (rand() % 10 == 0) ? "CPU (Fallback)" : "CUDA [GPU 0]";
        p.latency_ms = (rand() % 2000) / 1000.0;
        
        p.stats.shape = {1, 32, 4096};
        p.stats.dtype = "float16";
        p.stats.sparsity_rate = 50.0f + (rand() % 100) / 10.0f;
        p.stats.max_val = (rand() % 100) / 10.0f;
        p.stats.mean_val = 0.02f;
        packet_buffer.push(p);

        if (p.stats.max_val > 8.0f || type == 2) {
            AnomalyRecord r;
            r.timestamp = p.timestamp;
            if (p.stats.max_val > 8.0f) {
                r.message = "⚠ Outlier Feature Max > 8.0";
            } else {
                r.message = "✖ CUDA OOM Fallback on Host Memory.";
            }
            anomaly_buffer.push(r);
        }
    }
}

int main(int argc, const char* argv[]) {
    // Populate dummy topology
    app_state.topology.name = "llama-3-8b";
    app_state.topology.expanded = true;
    
    TopologyNode embed; embed.name = "embed_tokens";
    app_state.topology.children.push_back(embed);
    
    TopologyNode layers; layers.name = "layers"; layers.expanded = true;
    
    TopologyNode l0; l0.name = "layers.0";
    TopologyNode l1; l1.name = "layers.1"; l1.expanded = true; l1.is_active_target = true;
    TopologyNode l1_attn; l1_attn.name = "layers.1.attn";
    TopologyNode l1_mlp; l1_mlp.name = "layers.1.mlp";
    l1.children.push_back(l1_attn);
    l1.children.push_back(l1_mlp);
    
    TopologyNode l2; l2.name = "layers.2";
    layers.children.push_back(l0);
    layers.children.push_back(l1);
    layers.children.push_back(l2);
    
    app_state.topology.children.push_back(layers);

    std::thread generator(MockDataGenerator);

    auto screen = ScreenInteractive::Fullscreen();

    int tab_index = 0;
    std::vector<std::string> tab_entries = {
        "1. MODEL TOPOLOGY", 
        "2. LIVE PACKET STREAM", 
        "3. ATTENTION MATRIX VISUALIZER",
        "4. RUNTIME METRICS INSPECTOR",
        "5. NUMERICAL ANOMALY LEDGER"
    };

    auto tab_selection = Radiobox(&tab_entries, &tab_index);

    auto topology_comp = TopologyPane();
    auto packet_comp = PacketStreamPane();
    auto attention_comp = AttentionVisualizerPane();
    auto metrics_comp = MetricsPane();
    auto anomaly_comp = AnomalyPane();

    auto container = Container::Tab({
        topology_comp,
        packet_comp,
        attention_comp,
        metrics_comp,
        anomaly_comp
    }, &tab_index);

    // Global layout rendering
    auto renderer = Renderer(container, [&] {
        auto top_layout = hbox({
            window(text(" 1. MODEL TOPOLOGY ") | bold | (tab_index == 0 ? color(Color::Green) : color(Color::White)), topology_comp->Render()) | flex,
            window(text(" 2. LIVE PACKET STREAM ") | bold | (tab_index == 1 ? color(Color::Green) : color(Color::White)), packet_comp->Render()) | flex
        });

        auto bottom_layout = hbox({
            window(text(" 4. RUNTIME METRICS INSPECTOR ") | bold | (tab_index == 3 ? color(Color::Green) : color(Color::White)), metrics_comp->Render()) | flex,
            window(text(" 5. NUMERICAL ANOMALY LEDGER ") | bold | (tab_index == 4 ? color(Color::Green) : color(Color::White)), anomaly_comp->Render()) | flex
        });

        return vbox({
            text(" Local LLM Instrumentation Platform | [Tab]: Cycle Focus | [Q]: Quit App ") | bold | center,
            separator(),
            top_layout | flex,
            window(text(" 3. ATTENTION MATRIX VISUALIZER (HEAD 0) ") | bold | (tab_index == 2 ? color(Color::Green) : color(Color::White)), attention_comp->Render()) | flex,
            bottom_layout | size(HEIGHT, EQUAL, 10)
        });
    });

    // Global event handler
    renderer |= CatchEvent([&](Event event) {
        if (event == Event::Character('q') || event == Event::Character('Q')) {
            screen.Exit();
            return true;
        }
        if (event == Event::Tab) {
            tab_index = (tab_index + 1) % 5;
            return true;
        }
        if (event == Event::TabReverse) {
            tab_index = (tab_index + 4) % 5;
            return true;
        }
        return false;
    });

    std::atomic<bool> refresh_ui_continue = true;
    std::thread refresh_ui([&] {
        while (refresh_ui_continue) {
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
            screen.Post([&] { /* No-op to trigger re-render */ });
        }
    });

    screen.Loop(renderer);
    refresh_ui_continue = false;
    refresh_ui.join();
    generator.detach();

    return 0;
}
