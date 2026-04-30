#include "packet_parser.hpp"
#include "parsed_packet.hpp"
#include "mac.hpp"
#include <algorithm>
#include <array>

ParsedPacket PacketParser::ParsePacket(RawPacket &raw_packet) {
	std::array<uint8_t, 6> destination_mac_array;
	std::array<uint8_t, 6> source_mac_array;

	std::copy(
		raw_packet.byte_vec.begin(),
		raw_packet.byte_vec.begin() + 6,
		destination_mac_array.begin());
	std::copy(
		raw_packet.byte_vec.begin() + 6,
		raw_packet.byte_vec.begin() + 12,
		source_mac_array.begin());

	Mac destintation_mac(destination_mac_array);
	Mac source_mac(source_mac_array);

	EthernetHeader ethernet_header(destintation_mac, source_mac,
		ParseEtherType(raw_packet.byte_vec[12], raw_packet.byte_vec[13]));

	Body body;
	body.start_index = 14;
	body.length = raw_packet.byte_vec.size() - 14;

	return ParsedPacket(ethernet_header, body);
}

EtherType PacketParser::ParseEtherType(uint8_t first_byte, uint8_t second_byte) {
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