#pragma once
#include "parsed_packet.hpp"

// Renders detailed information about a single parsed packet.
// Shows each protocol layer that was successfully parsed.
class PacketDetailRenderer {
public:
	// Print the full detail view of a packet to stdout
	void PrintDetail(const ParsedPacket& packet);
};
