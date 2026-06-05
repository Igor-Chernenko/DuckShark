#pragma once
#include <string>
#include <cstdint>

// A flat, table-friendly summary of a parsed packet.
// Used by the TUI renderer to display packet rows without
// needing to know about optional protocol layers.
struct PacketSummary {
	size_t      id;
	std::string source_mac;
	std::string dest_mac;
	std::string ether_type;
	std::string source_ip;    // empty if no IP layer parsed
	std::string dest_ip;      // empty if no IP layer parsed
	std::string protocol;     // "TCP", "UDP", "ARP", "IPv4", etc.
	std::string source_port;  // empty if no transport layer parsed
	std::string dest_port;    // empty if no transport layer parsed
	size_t      length;
	std::string info;         // short one-line description
};
