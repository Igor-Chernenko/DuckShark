#pragma once
#include "ethernet_header.hpp"
#include "ipv4_header.hpp"
#include "tcp_header.hpp"
#include "udp_header.hpp"
#include "packet_summary.hpp"
#include <optional>
#include <string>

// A fully parsed packet, holding whichever protocol layers were
// successfully extracted from the raw bytes.
// Not every packet has all layers — use the std::optional fields
// to check what was parsed.
class ParsedPacket {
public:
	explicit ParsedPacket(EthernetHeader ethernet_header, size_t length)
		: ethernet_(ethernet_header), length_(length) {};

	// --- Accessors ---

	const EthernetHeader& Ethernet() const { return ethernet_; }
	const std::optional<Ipv4Header>& Ipv4() const { return ipv4_; }
	const std::optional<TcpHeader>& Tcp() const { return tcp_; }
	const std::optional<UdpHeader>& Udp() const { return udp_; }

	size_t Id() const { return id_; }
	size_t Length() const { return length_; }

	// Backward-compatible alias for Ethernet()
	const EthernetHeader& Header() const { return ethernet_; }

	// --- Setters (called by the parsing pipeline) ---

	void SetIpv4(Ipv4Header ipv4) { ipv4_ = ipv4; }
	void SetTcp(TcpHeader tcp) { tcp_ = tcp; }
	void SetUdp(UdpHeader udp) { udp_ = udp; }
	void SetId(size_t id) { id_ = id; }

	// Build a flat summary for the TUI table renderer
	PacketSummary Summary() const {
		PacketSummary s;
		s.id = id_;
		s.length = length_;
		s.source_mac = ethernet_.source_mac.GetMacString();
		s.dest_mac = ethernet_.dest_mac.GetMacString();
		s.ether_type = EtherTypeToString(ethernet_.ether_type);

		// Fill in IP info if the IPv4 layer was parsed
		if (ipv4_.has_value()) {
			s.source_ip = ipv4_->source_ip;
			s.dest_ip = ipv4_->dest_ip;
			s.protocol = IpProtocolToString(ipv4_->protocol);
		}
		else {
			// No IP layer — use EtherType as the protocol
			s.protocol = s.ether_type;
		}

		// Fill in port info if TCP or UDP was parsed
		if (tcp_.has_value()) {
			s.source_port = std::to_string(tcp_->source_port);
			s.dest_port = std::to_string(tcp_->dest_port);
			s.info = TcpFlagsToString(tcp_->flags)
				+ " Seq=" + std::to_string(tcp_->sequence_number);
		}
		else if (udp_.has_value()) {
			s.source_port = std::to_string(udp_->source_port);
			s.dest_port = std::to_string(udp_->dest_port);
			s.info = "Len=" + std::to_string(udp_->length);
		}

		return s;
	}

private:
	size_t id_ = 0;
	size_t length_;
	EthernetHeader ethernet_;
	std::optional<Ipv4Header> ipv4_;
	std::optional<TcpHeader>  tcp_;
	std::optional<UdpHeader>  udp_;
};