#include "packet_detail_renderer.hpp"
#include "ethernet_header.hpp"
#include "ipv4_header.hpp"
#include "tcp_header.hpp"
#include "udp_header.hpp"
#include <iostream>
#include <format>

void PacketDetailRenderer::PrintDetail(const ParsedPacket& packet) {
	std::cout << "\n========== Packet #" << packet.Id() << " ==========";
	std::cout << "  (" << packet.Length() << " bytes)\n";

	// --- Ethernet Layer ---
	const EthernetHeader& eth = packet.Ethernet();
	std::cout << "\n--- Ethernet ---\n";
	std::cout << "  Destination MAC: " << eth.dest_mac.GetMacString() << '\n';
	std::cout << "  Source MAC:      " << eth.source_mac.GetMacString() << '\n';
	std::cout << "  EtherType:       " << EtherTypeToString(eth.ether_type) << '\n';

	// --- IPv4 Layer ---
	if (packet.Ipv4().has_value()) {
		const Ipv4Header& ip = packet.Ipv4().value();
		std::cout << "\n--- IPv4 ---\n";
		std::cout << "  Version:         " << static_cast<int>(ip.version) << '\n';
		std::cout << "  Header Length:   " << ip.header_byte_length << " bytes"
		          << " (IHL=" << static_cast<int>(ip.ihl) << ")\n";
		std::cout << "  Total Length:    " << ip.total_length << " bytes\n";
		std::cout << "  TTL:             " << static_cast<int>(ip.ttl) << '\n';
		std::cout << "  Protocol:        " << IpProtocolToString(ip.protocol)
		          << " (" << static_cast<int>(static_cast<uint8_t>(ip.protocol)) << ")\n";
		std::cout << "  Source IP:       " << ip.source_ip << '\n';
		std::cout << "  Destination IP:  " << ip.dest_ip << '\n';
	}

	// --- TCP Layer ---
	if (packet.Tcp().has_value()) {
		const TcpHeader& tcp = packet.Tcp().value();
		std::cout << "\n--- TCP ---\n";
		std::cout << "  Source Port:     " << tcp.source_port << '\n';
		std::cout << "  Dest Port:       " << tcp.dest_port << '\n';
		std::cout << "  Sequence:        " << tcp.sequence_number << '\n';
		std::cout << "  Acknowledgement: " << tcp.ack_number << '\n';
		std::cout << "  Data Offset:     " << static_cast<int>(tcp.data_offset)
		          << " (" << tcp.data_offset * 4 << " bytes)\n";
		std::cout << "  Flags:           " << TcpFlagsToString(tcp.flags)
		          << std::format(" (0x{:02x})", tcp.flags) << '\n';
		std::cout << "  Window Size:     " << tcp.window_size << '\n';
	}

	// --- UDP Layer ---
	if (packet.Udp().has_value()) {
		const UdpHeader& udp = packet.Udp().value();
		std::cout << "\n--- UDP ---\n";
		std::cout << "  Source Port:     " << udp.source_port << '\n';
		std::cout << "  Dest Port:       " << udp.dest_port << '\n';
		std::cout << "  Length:          " << udp.length << '\n';
		std::cout << "  Checksum:        " << std::format("0x{:04x}", udp.checksum) << '\n';
	}

	std::cout << "\n================================\n";
}
