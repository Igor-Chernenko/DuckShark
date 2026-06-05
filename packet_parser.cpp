#include "packet_parser.hpp"
#include "ethernet_parser.hpp"
#include "ipv4_parser.hpp"
#include "tcp_parser.hpp"
#include "udp_parser.hpp"

// The parsing pipeline:
//   Raw bytes -> Ethernet -> (IPv4) -> (TCP or UDP)
// Each layer is parsed only if the previous layer indicates
// that protocol is present. If any layer fails to parse
// (e.g. packet too short), we stop and return what we have.

ParsedPacket PacketParser::ParsePacket(const RawPacket& raw_packet) {
	const auto& bytes = raw_packet.byte_vec;
	size_t packet_length = bytes.size();

	// Step 1: Parse the Ethernet header (first 14 bytes)
	auto ethernet = EthernetParser::Parse(bytes);
	if (!ethernet.has_value()) {
		// Packet too short for Ethernet — create a minimal placeholder
		Mac empty_mac(std::array<uint8_t, 6>{0, 0, 0, 0, 0, 0});
		EthernetHeader fallback{ empty_mac, empty_mac, EtherType::UnknownType };
		return ParsedPacket(fallback, packet_length);
	}

	ParsedPacket packet(ethernet.value(), packet_length);

	// Step 2: If EtherType is IPv4, parse the IPv4 header
	if (ethernet->ether_type == EtherType::IPv4) {
		// IPv4 data starts at byte 14 (right after Ethernet header)
		const uint8_t* ip_data = bytes.data() + 14;
		size_t ip_available = packet_length - 14;

		auto ipv4 = Ipv4Parser::Parse(ip_data, ip_available);
		if (ipv4.has_value()) {
			packet.SetIpv4(ipv4.value());

			// Step 3: Parse transport layer based on IPv4 protocol field
			const uint8_t* transport_data = ip_data + ipv4->header_byte_length;
			size_t transport_available = ip_available - ipv4->header_byte_length;

			if (ipv4->protocol == IpProtocol::TCP) {
				auto tcp = TcpParser::Parse(transport_data, transport_available);
				if (tcp.has_value()) {
					packet.SetTcp(tcp.value());
				}
			}
			else if (ipv4->protocol == IpProtocol::UDP) {
				auto udp = UdpParser::Parse(transport_data, transport_available);
				if (udp.has_value()) {
					packet.SetUdp(udp.value());
				}
			}
		}
	}

	return packet;
}