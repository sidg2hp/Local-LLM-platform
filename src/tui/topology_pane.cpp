#include "panes.h"
#include <ftxui/dom/elements.hpp>
#include <ftxui/component/component.hpp>
#include <ftxui/component/component_base.hpp>

using namespace ftxui;

namespace tracer {

class TopologyComponentBase : public ComponentBase {
public:
    TopologyComponentBase() {}

    Element Render() override {
        return RenderNode(app_state.topology, 0);
    }

private:
    Element RenderNode(const TopologyNode& node, int depth) {
        std::string indent(depth * 2, ' ');
        std::string prefix = node.children.empty() ? "● " : (node.expanded ? "▼ " : "► ");
        
        Element el = text(indent + prefix + node.name);
        
        if (node.is_active_target) {
            el = el | color(Color::Green) | bold;
            el = hbox({el, text(" [Active Capture Target]") | color(Color::Yellow)});
        }

        if (!node.expanded || node.children.empty()) {
            return el;
        }

        Elements children_elements;
        children_elements.push_back(el);
        for (const auto& child : node.children) {
            children_elements.push_back(RenderNode(child, depth + 1));
        }
        return vbox(std::move(children_elements));
    }
};

Component TopologyPane() {
    return Make<TopologyComponentBase>();
}

} // namespace tracer
