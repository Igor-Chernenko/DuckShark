#include "packet_table_renderer.hpp"
#include <iostream>
#include <iomanip>

void PacketTableRenderer::PrintHeader() {
	// Column widths chosen to fit typical packet data
	std::cout << "|" << std::setw(6)  << "ID"
	          << "|" << std::setw(17) << "Source IP"
	          << "|" << std::setw(17) << "Dest IP"
	          << "|" << std::setw(8)  << "Proto"
	          << "|" << std::setw(7)  << "SrcPrt"
	          << "|" << std::setw(7)  << "DstPrt"
	          << "|" << std::setw(7)  << "Len"
	          << "|" << std::setw(24) << "Info"
	          << "|" << '\n';

	// Separator line
	std::cout << "|" << std::setfill('-')
	          << std::setw(6)  << ""
	          << "|" << std::setw(17) << ""
	          << "|" << std::setw(17) << ""
	          << "|" << std::setw(8)  << ""
	          << "|" << std::setw(7)  << ""
	          << "|" << std::setw(7)  << ""
	          << "|" << std::setw(7)  << ""
	          << "|" << std::setw(24) << ""
	          << "|" << '\n' << std::setfill(' ');
}

void PacketTableRenderer::PrintRow(const PacketSummary& summary) {
	// If no IP is available, show MAC info in the IP columns as fallback
	std::string src_display = summary.source_ip.empty() ? summary.source_mac : summary.source_ip;
	std::string dst_display = summary.dest_ip.empty()   ? summary.dest_mac   : summary.dest_ip;

	// Truncate long strings to fit column widths
	if (src_display.length() > 16) src_display = src_display.substr(0, 16);
	if (dst_display.length() > 16) dst_display = dst_display.substr(0, 16);

	std::string info = summary.info;
	if (info.length() > 23) info = info.substr(0, 23);

	std::cout << "|" << std::setw(6)  << summary.id
	          << "|" << std::setw(17) << src_display
	          << "|" << std::setw(17) << dst_display
	          << "|" << std::setw(8)  << summary.protocol
	          << "|" << std::setw(7)  << summary.source_port
	          << "|" << std::setw(7)  << summary.dest_port
	          << "|" << std::setw(7)  << summary.length
	          << "|" << std::setw(24) << info
	          << "|" << '\n';
}
