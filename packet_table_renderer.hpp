#pragma once
#include "packet_summary.hpp"

// Renders a live packet table to the console.
// Each row shows one packet summary in a fixed-width column layout.
class PacketTableRenderer {
public:
	// Print the column headers and separator line
	void PrintHeader();

	// Print one packet row from a summary
	void PrintRow(const PacketSummary& summary);
};
