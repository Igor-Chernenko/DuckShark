#pragma once
#include <vector>
#include "parsed_packet.hpp"

class PacketStorage {
public:
	void AddPacket(const ParsedPacket& new_packet) { packets_.push_back(new_packet); }
private:
	std::vector<ParsedPacket> packets_;
};