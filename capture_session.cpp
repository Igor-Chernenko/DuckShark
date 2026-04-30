#include "capture_session.hpp"
#include <stdexcept>

CaptureSession::CaptureSession(CaptureConfig config) {
    this->capture_handle_ = config.GetHandle();
}

std::optional<RawPacket> CaptureSession::nextPacket() {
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