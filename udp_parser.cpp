#include "udp_parser.hpp"

// UDP header layout (always exactly 8 bytes):
//   Bytes 0-1: Source Port (big-endian)
//   Bytes 2-3: Destination Port (big-endian)
//   Bytes 4-5: Length — total UDP datagram size including header (big-endian)
//   Bytes 6-7: Checksum (big-endian)

std::optional<UdpHeader> UdpParser::Parse(const uint8_t* data, size_t length) {
	// Need at least 8 bytes for the UDP header
	if (length < 8) {
		return std::nullopt;
	}

	UdpHeader header;

	// Source port: bytes 0-1 (big-endian)
	header.source_port = (static_cast<uint16_t>(data[0]) << 8) | data[1];

	// Destination port: bytes 2-3 (big-endian)
	header.dest_port = (static_cast<uint16_t>(data[2]) << 8) | data[3];

	// Length: bytes 4-5 (big-endian)
	header.length = (static_cast<uint16_t>(data[4]) << 8) | data[5];

	// Checksum: bytes 6-7 (big-endian)
	header.checksum = (static_cast<uint16_t>(data[6]) << 8) | data[7];

	return header;
}
