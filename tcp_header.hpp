#pragma once
#include <cstdint>
#include <string>

// TCP flag bit positions within the flags byte
namespace TcpFlags {
	constexpr uint8_t FIN = 0x01;
	constexpr uint8_t SYN = 0x02;
	constexpr uint8_t RST = 0x04;
	constexpr uint8_t PSH = 0x08;
	constexpr uint8_t ACK = 0x10;
	constexpr uint8_t URG = 0x20;
}

// Convert a raw flags byte into a human-readable string like "SYN ACK"
inline std::string TcpFlagsToString(uint8_t flags) {
	std::string result;
	if (flags & TcpFlags::URG) result += "URG ";
	if (flags & TcpFlags::ACK) result += "ACK ";
	if (flags & TcpFlags::PSH) result += "PSH ";
	if (flags & TcpFlags::RST) result += "RST ";
	if (flags & TcpFlags::SYN) result += "SYN ";
	if (flags & TcpFlags::FIN) result += "FIN ";
	// Remove trailing space if any flags were set
	if (!result.empty()) result.pop_back();
	return result;
}

// Parsed TCP segment header fields
// TCP header layout (minimum 20 bytes):
//   Bytes 0-1:   Source Port
//   Bytes 2-3:   Destination Port
//   Bytes 4-7:   Sequence Number
//   Bytes 8-11:  Acknowledgement Number
//   Byte 12:     Data Offset (upper nibble, in 32-bit words)
//   Byte 13:     Flags (SYN, ACK, FIN, RST, PSH, URG)
//   Bytes 14-15: Window Size
struct TcpHeader {
	uint16_t source_port;
	uint16_t dest_port;
	uint32_t sequence_number;
	uint32_t ack_number;
	uint8_t  data_offset;   // header length in 32-bit words
	uint8_t  flags;         // raw flags byte
	uint16_t window_size;
};
