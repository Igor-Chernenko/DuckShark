#pragma once
#include "ipv4_header.hpp"
#include <optional>
#include <cstdint>

class Ipv4Parser {
public:
	// Parse raw bytes starting at the IPv4 header into an Ipv4Header.
	// 'data' points to the first byte of the IP header (after Ethernet).
	// 'length' is the number of bytes available from 'data' onward.
	// Returns std::nullopt if data is too short or version != 4.
	[[nodiscard]] static std::optional<Ipv4Header> Parse(const uint8_t* data, size_t length);
};
