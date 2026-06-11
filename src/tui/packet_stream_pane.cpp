#include "panes.h"
#include <ftxui/dom/elements.hpp>
#include <ftxui/dom/table.hpp>
#include <ftxui/component/component.hpp>
#include <algorithm>

using namespace ftxui;

namespace tracer {

class PacketStreamComponentBase : public ComponentBase {
public:
    Element Render() override {
        auto packets = packet_buffer.get_all();
        
        std::vector<std::vector<std::string>> table_data;
        table_data.push_back({"ID", "TIMESTAMP", "LAYER TYPE", "COMPUTE DEVICE"});
        
        // Show last N packets
        int max_rows = 15;
        int start_idx = std::max(0, (int)packets.size() - max_rows);
        for (int i = start_idx; i < packets.size(); ++i) {
            const auto& p = packets[i];
            table_data.push_back({
                std::to_string(p.id),
                p.timestamp,
                p.layer_type,
                p.compute_device
            });
        }
        
        auto table = Table(table_data);
        table.SelectAll().Border(LIGHT);
        table.SelectRow(0).Decorate(bold);
        table.SelectRow(0).SeparatorVertical(LIGHT);
        table.SelectRow(0).Border(DOUBLE);
        
        // Color specific layers
        for (int i = 1; i < table_data.size(); ++i) {
            if (table_data[i][2].find("Attn") != std::string::npos) {
                table.SelectRow(i).DecorateCells(color(Color::Cyan));
            } else if (table_data[i][2].find("MLP") != std::string::npos) {
                table.SelectRow(i).DecorateCells(color(Color::Magenta));
            }
        }
        
        return table.Render();
    }
};

Component PacketStreamPane() {
    return Make<PacketStreamComponentBase>();
}

} // namespace tracer
