#include "ethernet_parser.hpp"
#include <algorithm>
#include <array>

// Ethernet frame layout:
//   Bytes 0-5:   Destination MAC (6 bytes)
//   Bytes 6-11:  Source MAC (6 bytes)
//   Bytes 12-13: EtherType (2 bytes)
//   Total minimum: 14 bytes

std::optional<EthernetHeader> EthernetParser::Parse(const std::vector<uint8_t>& bytes) {
	// Safety check: need at least 14 bytes for a valid Ethernet header
	if (bytes.size() < 14) {
		return std::nullopt;
	}

	// Extract destination MAC (bytes 0-5)
	std::array<uint8_t, 6> dest_mac_bytes;
	std::copy(bytes.begin(), bytes.begin() + 6, dest_mac_bytes.begin());

	// Extract source MAC (bytes 6-11)
	std::array<uint8_t, 6> src_mac_bytes;
	std::copy(bytes.begin() + 6, bytes.begin() + 12, src_mac_bytes.begin());

	Mac dest_mac(dest_mac_bytes);
	Mac source_mac(src_mac_bytes);

	EtherType ether_type = ParseEtherType(bytes[12], bytes[13]);

	return EthernetHeader{ dest_mac, source_mac, ether_type };
}

EtherType EthernetParser::ParseEtherType(uint8_t first_byte, uint8_t second_byte) {
	// EtherType field is big-endian, common values:
	//   0x0800 = IPv4
	//   0x0806 = ARP
	//   0x86DD = IPv6
	if (first_byte == 0x08 && second_byte == 0x00) {
		return EtherType::IPv4;
	}
	if (first_byte == 0x08 && second_byte == 0x06) {
		return EtherType::ARP;
	}
	if (first_byte == 0x86 && second_byte == 0xDD) {
		return EtherType::IPv6;
	}
	return EtherType::UnknownType;
}
