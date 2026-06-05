#pragma once
#include <cstdint>
#include <string>

// Well-known IP protocol numbers (from the IPv4 header Protocol field)
enum class IpProtocol : uint8_t {
	ICMP = 1,
	TCP  = 6,
	UDP  = 17,
	Unknown = 255
};

inline std::string IpProtocolToString(IpProtocol proto) {
	switch (proto) {
		case IpProtocol::ICMP: return "ICMP";
		case IpProtocol::TCP:  return "TCP";
		case IpProtocol::UDP:  return "UDP";
		default:               return "Other";
	}
}

inline IpProtocol IpProtocolFromByte(uint8_t byte) {
	switch (byte) {
		case 1:  return IpProtocol::ICMP;
		case 6:  return IpProtocol::TCP;
		case 17: return IpProtocol::UDP;
		default: return IpProtocol::Unknown;
	}
}

// Parsed IPv4 header fields
// IPv4 header layout (minimum 20 bytes):
//   Byte 0:     Version (upper nibble) + IHL (lower nibble)
//   Bytes 2-3:  Total Length
//   Byte 8:     TTL (Time to Live)
//   Byte 9:     Protocol (TCP=6, UDP=17, ICMP=1)
//   Bytes 12-15: Source IP address
//   Bytes 16-19: Destination IP address
struct Ipv4Header {
	uint8_t     version;            // should be 4
	uint8_t     ihl;                // Internet Header Length in 32-bit words
	uint16_t    total_length;       // total IP datagram length in bytes
	uint8_t     ttl;                // time to live
	IpProtocol  protocol;           // transport layer protocol
	std::string source_ip;          // dotted decimal, e.g. "192.168.1.1"
	std::string dest_ip;            // dotted decimal, e.g. "10.0.0.1"
	size_t      header_byte_length; // ihl * 4, used to locate the transport payload
};
