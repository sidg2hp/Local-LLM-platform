#include "panes.h"
#include <ftxui/dom/elements.hpp>
#include <ftxui/component/component.hpp>

using namespace ftxui;

namespace tracer {

class AttentionVisualizerComponentBase : public ComponentBase {
public:
    Element Render() override {
        std::vector<std::string> tokens = {"[I]", "[want]", "[it]", "[to]", "[be]", "[keyboard]", "[driven]"};
        
        Elements rows;
        // Header
        Elements header_row;
        header_row.push_back(text(std::string(10, ' '))); // empty corner
        for (const auto& t : tokens) {
            header_row.push_back(text(t) | size(WIDTH, EQUAL, 10));
        }
        rows.push_back(hbox(std::move(header_row)));
        
        // Rows
        for (int i = 0; i < tokens.size(); ++i) {
            Elements row;
            row.push_back(text(tokens[i]) | size(WIDTH, EQUAL, 10));
            for (int j = 0; j < tokens.size(); ++j) {
                // Mock varying intensities
                float weight = (rand() % 100) / 100.0f;
                std::string block;
                Color c;
                if (weight > 0.8) { block = "██"; c = Color::White; }
                else if (weight > 0.5) { block = "▓▓"; c = Color::GrayLight; }
                else if (weight > 0.2) { block = "▒▒"; c = Color::GrayDark; }
                else { block = "░░"; c = Color::Black; }
                
                if (i == j) {
                    block = "██"; c = Color::Yellow; // strong self attention
                }
                
                row.push_back(text(block) | color(c) | size(WIDTH, EQUAL, 10));
            }
            rows.push_back(hbox(std::move(row)));
        }
        
        return vbox(std::move(rows));
    }
};

Component AttentionVisualizerPane() {
    return Make<AttentionVisualizerComponentBase>();
}

} // namespace tracer
