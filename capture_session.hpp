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
	void AddPacket(ParsedPacket parsed_packet);
	size_t GetCount() { return packet_count_; }

private:
	pcap_t* capture_handle_;
	PacketStorage parsed_packets_;
	size_t packet_count_;
};