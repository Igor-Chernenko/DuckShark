#pragma once
#include "capture_config.hpp"
#include "packet_storage.hpp"
#include <optional>
#include <vector>

struct RawPacket {
	bpf_u_int32 captured_length;
	bpf_u_int32 original_length;
	std::vector<uint8_t> byte_vec;
};

class CaptureSession {
	static constexpr int TIMEOUT_ERROR = 0;
	static constexpr int RUNTIME_ERROR = -1;
	static constexpr int EOF_ERROR = -2;

public:
	explicit CaptureSession(CaptureConfig config);
	[[nodiscard]] std::optional<RawPacket> NextPacket();

	// Store a parsed packet and return its assigned ID
	size_t AddPacket(ParsedPacket parsed_packet);

	// Retrieve a stored packet by ID
	const ParsedPacket& GetPacket(size_t id) const { return parsed_packets_.GetPacket(id); }

	// Total number of captured packets
	size_t GetCount() const { return parsed_packets_.Count(); }

	// Read-only access to the full storage
	const PacketStorage& GetStorage() const { return parsed_packets_; }

private:
	pcap_t* capture_handle_;
	PacketStorage parsed_packets_;
};