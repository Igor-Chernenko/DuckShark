#pragma once
#include "ethernet_header.hpp"
#include <vector>
#include <optional>
#include <cstdint>

class EthernetParser {
public:
	// Parse the first 14 bytes of raw packet data into an EthernetHeader.
	// Returns std::nullopt if the packet is too short (< 14 bytes).
	[[nodiscard]] static std::optional<EthernetHeader> Parse(const std::vector<uint8_t>& bytes);

private:
	// Interpret the two EtherType bytes into our enum
	static EtherType ParseEtherType(uint8_t first_byte, uint8_t second_byte);
};
