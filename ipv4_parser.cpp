#include "ipv4_parser.hpp"
#include <format>

// IPv4 header layout (minimum 20 bytes):
//   Byte 0:       Version (upper 4 bits) + IHL (lower 4 bits)
//   Byte 1:       Type of Service / DSCP
//   Bytes 2-3:    Total Length (big-endian)
//   Bytes 4-5:    Identification
//   Bytes 6-7:    Flags + Fragment Offset
//   Byte 8:       TTL (Time to Live)
//   Byte 9:       Protocol (1=ICMP, 6=TCP, 17=UDP)
//   Bytes 10-11:  Header Checksum
//   Bytes 12-15:  Source IP Address
//   Bytes 16-19:  Destination IP Address
//   Bytes 20+:    Options (if IHL > 5)

std::optional<Ipv4Header> Ipv4Parser::Parse(const uint8_t* data, size_t length) {
	// Need at least 20 bytes for the minimum IPv4 header
	if (length < 20) {
		return std::nullopt;
	}

	// Byte 0: upper nibble = version, lower nibble = IHL
	uint8_t version = (data[0] >> 4) & 0x0F;
	uint8_t ihl = data[0] & 0x0F;

	// Version must be 4 for IPv4
	if (version != 4) {
		return std::nullopt;
	}

	// IHL is the header length in 32-bit words (minimum 5 = 20 bytes)
	size_t header_byte_length = static_cast<size_t>(ihl) * 4;
	if (header_byte_length < 20 || header_byte_length > length) {
		return std::nullopt;
	}

	// Total length: bytes 2-3, big-endian
	uint16_t total_length = (static_cast<uint16_t>(data[2]) << 8) | data[3];

	// TTL: byte 8
	uint8_t ttl = data[8];

	// Protocol: byte 9
	IpProtocol protocol = IpProtocolFromByte(data[9]);

	// Source IP: bytes 12-15, each byte is one octet
	std::string source_ip = std::format("{}.{}.{}.{}",
		data[12], data[13], data[14], data[15]);

	// Destination IP: bytes 16-19
	std::string dest_ip = std::format("{}.{}.{}.{}",
		data[16], data[17], data[18], data[19]);

	Ipv4Header header;
	header.version = version;
	header.ihl = ihl;
	header.total_length = total_length;
	header.ttl = ttl;
	header.protocol = protocol;
	header.source_ip = source_ip;
	header.dest_ip = dest_ip;
	header.header_byte_length = header_byte_length;

	return header;
}
