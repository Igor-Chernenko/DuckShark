#pragma once
#include <cstdint>

// Parsed UDP datagram header fields
// UDP header layout (always 8 bytes):
//   Bytes 0-1: Source Port
//   Bytes 2-3: Destination Port
//   Bytes 4-5: Length (header + data)
//   Bytes 6-7: Checksum
struct UdpHeader {
	uint16_t source_port;
	uint16_t dest_port;
	uint16_t length;
	uint16_t checksum;
};
