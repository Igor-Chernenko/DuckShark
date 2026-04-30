#pragma once
#include "capture_session.hpp"
#include "parsed_packet.hpp"
#include "mac.hpp"

class PacketParser {
public:
	ParsedPacket ParsePacket(RawPacket& raw_packet);
	EtherType ParseEtherType(uint8_t first_byte, uint8_t second_byte);
};