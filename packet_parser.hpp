#pragma once
#include "capture_session.hpp"
#include "parsed_packet.hpp"

// Main entry point for the packet parsing pipeline.
// Internally delegates to EthernetParser, Ipv4Parser, TcpParser, UdpParser.
// The pipeline works layer by layer:
//   1. Parse Ethernet header
//   2. If EtherType is IPv4, parse IPv4 header
//   3. If IPv4 protocol is TCP, parse TCP header
//   4. If IPv4 protocol is UDP, parse UDP header
class PacketParser {
public:
	[[nodiscard]] ParsedPacket ParsePacket(const RawPacket& raw_packet);
};