#include "tcp_parser.hpp"

// TCP header layout (minimum 20 bytes):
//   Bytes 0-1:   Source Port (big-endian)
//   Bytes 2-3:   Destination Port (big-endian)
//   Bytes 4-7:   Sequence Number (big-endian)
//   Bytes 8-11:  Acknowledgement Number (big-endian)
//   Byte 12:     Data Offset (upper 4 bits) — header length in 32-bit words
//   Byte 13:     Flags (lower 6 bits: URG ACK PSH RST SYN FIN)
//   Bytes 14-15: Window Size (big-endian)
//   Bytes 16-17: Checksum
//   Bytes 18-19: Urgent Pointer

std::optional<TcpHeader> TcpParser::Parse(const uint8_t* data, size_t length) {
	// Need at least 20 bytes for the minimum TCP header
	if (length < 20) {
		return std::nullopt;
	}

	TcpHeader header;

	// Source port: bytes 0-1 (big-endian)
	header.source_port = (static_cast<uint16_t>(data[0]) << 8) | data[1];

	// Destination port: bytes 2-3 (big-endian)
	header.dest_port = (static_cast<uint16_t>(data[2]) << 8) | data[3];

	// Sequence number: bytes 4-7 (big-endian)
	header.sequence_number =
		(static_cast<uint32_t>(data[4]) << 24) |
		(static_cast<uint32_t>(data[5]) << 16) |
		(static_cast<uint32_t>(data[6]) << 8)  |
		 static_cast<uint32_t>(data[7]);

	// Acknowledgement number: bytes 8-11 (big-endian)
	header.ack_number =
		(static_cast<uint32_t>(data[8])  << 24) |
		(static_cast<uint32_t>(data[9])  << 16) |
		(static_cast<uint32_t>(data[10]) << 8)  |
		 static_cast<uint32_t>(data[11]);

	// Data offset: upper 4 bits of byte 12 (header length in 32-bit words)
	header.data_offset = (data[12] >> 4) & 0x0F;

	// Flags: byte 13 (lower 6 bits)
	header.flags = data[13] & 0x3F;

	// Window size: bytes 14-15 (big-endian)
	header.window_size = (static_cast<uint16_t>(data[14]) << 8) | data[15];

	return header;
}
