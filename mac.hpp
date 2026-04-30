#pragma once
#include <stdint.h>
#include <pcap.h>
#include <array>
#include <string>
#include <format>

enum EtherType {UnknownType, ARP, IPv4, IPv6};


class Mac {
public:
	explicit Mac(std::array<uint8_t, 6> bytes) : bytes_(bytes){};
	std::string GetMacString() const {
		return std::format("{:02x}:{:02x}:{:02x}:{:02x}:{:02x}:{:02x}",
			bytes_[0], bytes_[1], bytes_[2],
			bytes_[3], bytes_[4], bytes_[5]);
	}
private: 
	std::array<uint8_t, 6> bytes_;
};