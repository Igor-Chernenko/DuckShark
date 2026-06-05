#include "capture_session.hpp"
#include <stdexcept>

CaptureSession::CaptureSession(CaptureConfig config) {
    //PASS BY REFERENCE CHANGE THIS LATER
    pcap_t* handle = config.GetHandle();
    if (handle == nullptr) {
        throw std::runtime_error("bad handle");
    }
    this->capture_handle_ = handle;
}

std::optional<RawPacket> CaptureSession::NextPacket() {
    struct pcap_pkthdr* header;
    const u_char* data;
    int result = pcap_next_ex(capture_handle_, &header, &data);

    if (result == TIMEOUT_ERROR) {
        return std::nullopt; // timeout, no packet yet
    }
    if (result == RUNTIME_ERROR || result == EOF_ERROR) {
        throw std::runtime_error("pcap_next_ex failed");
    }

    RawPacket packet;
    packet.captured_length = header->caplen;
    packet.original_length = header->len;
    packet.byte_vec.assign(data, data + header->caplen);
    return packet;
}

size_t CaptureSession::AddPacket(ParsedPacket parsed_packet) {
    return parsed_packets_.AddPacket(std::move(parsed_packet));
}