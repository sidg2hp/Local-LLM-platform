#include "panes.h"
#include <ftxui/dom/elements.hpp>
#include <ftxui/component/component.hpp>
#include <algorithm>

using namespace ftxui;

namespace tracer {

class AnomalyComponentBase : public ComponentBase {
public:
    Element Render() override {
        auto anomalies = anomaly_buffer.get_all();
        
        if (anomalies.empty()) {
            return text("No anomalies detected.") | color(Color::Green);
        }
        
        Elements rows;
        // Show last N anomalies
        int max_rows = 10;
        int start_idx = std::max(0, (int)anomalies.size() - max_rows);
        for (int i = start_idx; i < anomalies.size(); ++i) {
            const auto& a = anomalies[i];
            
            Color c = Color::Yellow;
            if (a.message.find("OOM") != std::string::npos || a.message.find("✖") != std::string::npos) {
                c = Color::Red;
            }
            
            rows.push_back(hbox({
                text(a.timestamp + " ") | dim,
                text(a.message) | color(c) | bold
            }));
        }
        
        return vbox(std::move(rows));
    }
};

Component AnomalyPane() {
    return Make<AnomalyComponentBase>();
}

} // namespace tracer
