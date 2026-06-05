#pragma once
#include "udp_header.hpp"
#include <optional>
#include <cstdint>

class UdpParser {
public:
	// Parse raw bytes starting at the UDP header into a UdpHeader.
	// 'data' points to the first byte of the UDP datagram (after IP header).
	// 'length' is the number of bytes available from 'data' onward.
	// Returns std::nullopt if data is too short (< 8 bytes).
	[[nodiscard]] static std::optional<UdpHeader> Parse(const uint8_t* data, size_t length);
};
