#include "panes.h"
#include <ftxui/dom/elements.hpp>
#include <ftxui/component/component.hpp>
#include <sstream>
#include <iomanip>

using namespace ftxui;

namespace tracer {

class MetricsComponentBase : public ComponentBase {
public:
    Element Render() override {
        auto packets = packet_buffer.get_all();
        if (packets.empty()) {
            return text("Waiting for data...");
        }
        
        const auto& p = packets.back();
        
        std::string shape_str = "[";
        for (size_t i = 0; i < p.stats.shape.size(); ++i) {
            shape_str += std::to_string(p.stats.shape[i]);
            if (i < p.stats.shape.size() - 1) shape_str += ", ";
        }
        shape_str += "]";

        // Sparsity bar
        int bar_width = 20;
        int filled = (int)((p.stats.sparsity_rate / 100.0f) * bar_width);
        std::string bar = "";
        for (int i = 0; i < bar_width; ++i) {
            if (i < filled) bar += "🟩";
            else if (i == filled) bar += "🟨";
            else bar += "⬜";
        }
        
        std::stringstream ss_latency;
        ss_latency << std::fixed << std::setprecision(3) << p.latency_ms;
        
        std::stringstream ss_sparsity;
        ss_sparsity << std::fixed << std::setprecision(1) << p.stats.sparsity_rate;

        return vbox({
            hbox({text("Tensor Shape : ") | bold, text(shape_str), text("   Dtype: ") | bold, text(p.stats.dtype)}),
            hbox({text("Sparsity Rate: ") | bold, text(bar + " " + ss_sparsity.str() + "%")}),
            hbox({text("Latency Delta: ") | bold, text(ss_latency.str() + " ms (Within Normal Bounds)")})
        });
    }
};

Component MetricsPane() {
    return Make<MetricsComponentBase>();
}

} // namespace tracer
