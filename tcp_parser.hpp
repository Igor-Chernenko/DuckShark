#pragma once
#include "tcp_header.hpp"
#include <optional>
#include <cstdint>

class TcpParser {
public:
	// Parse raw bytes starting at the TCP header into a TcpHeader.
	// 'data' points to the first byte of the TCP segment (after IP header).
	// 'length' is the number of bytes available from 'data' onward.
	// Returns std::nullopt if data is too short (< 20 bytes).
	[[nodiscard]] static std::optional<TcpHeader> Parse(const uint8_t* data, size_t length);
};
