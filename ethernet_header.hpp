#pragma once
#include "mac.hpp"
#include <string>

// Ethernet frame header — first 14 bytes of every Ethernet frame
// Bytes 0-5:   Destination MAC address
// Bytes 6-11:  Source MAC address  
// Bytes 12-13: EtherType (protocol identifier)
struct EthernetHeader {
	Mac dest_mac;
	Mac source_mac;
	EtherType ether_type;
};

inline std::string EtherTypeToString(EtherType type) {
	switch (type) {
		case EtherType::IPv4: return "IPv4";
		case EtherType::IPv6: return "IPv6";
		case EtherType::ARP:  return "ARP";
		default:              return "Unknown";
	}
}
