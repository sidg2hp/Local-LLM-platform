#pragma once
#include <ftxui/component/component.hpp>
#include "models.h"
#include "ring_buffer.h"

namespace tracer {

extern RingBuffer<Packet> packet_buffer;
extern RingBuffer<AnomalyRecord> anomaly_buffer;
extern AppState app_state;

ftxui::Component TopologyPane();
ftxui::Component PacketStreamPane();
ftxui::Component AttentionVisualizerPane();
ftxui::Component MetricsPane();
ftxui::Component AnomalyPane();

} // namespace tracer
