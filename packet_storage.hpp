#pragma once
#include <vector>
#include <optional>
#include <functional>
#include <stdexcept>
#include "parsed_packet.hpp"

// Stores parsed packets in memory with sequential IDs.
// The display layer reads from storage rather than from raw capture data.
class PacketStorage {
public:
	// Add a parsed packet, assign it an ID, and return that ID.
	size_t AddPacket(ParsedPacket packet) {
		size_t id = packets_.size();
		packet.SetId(id);
		packets_.push_back(std::move(packet));
		return id;
	}

	// Retrieve a packet by ID. Throws if out of range.
	const ParsedPacket& GetPacket(size_t id) const {
		if (id >= packets_.size()) {
			throw std::out_of_range("Packet ID out of range");
		}
		return packets_[id];
	}

	// Retrieve a packet by ID without throwing.
	// Returns nullopt if the ID doesn't exist.
	std::optional<std::reference_wrapper<const ParsedPacket>> TryGetPacket(size_t id) const {
		if (id >= packets_.size()) {
			return std::nullopt;
		}
		return std::cref(packets_[id]);
	}

	// Total number of stored packets
	size_t Count() const { return packets_.size(); }

	// Access the full packet list (for iteration)
	const std::vector<ParsedPacket>& AllPackets() const { return packets_; }

private:
	std::vector<ParsedPacket> packets_;
};