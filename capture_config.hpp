#pragma once

#include <string>
#include <pcap.h>

class CaptureConfig {
public:
    char errbuf[PCAP_ERRBUF_SIZE]{};

    explicit CaptureConfig(
        std::string interfaceName,
        int snaplen = 65535,
        bool promiscuous = false,
        int timeoutMs = 1000):  
            interface_name_(std::move(interfaceName)),
            snap_len_(snaplen),
            promiscuous_(promiscuous),
            timeout_ms_(timeoutMs) {};

    pcap_t* GetHandle() {
        return pcap_open_live(
            interface_name_.c_str(),
            snap_len_,
            promiscuous_,
            timeout_ms_,
            errbuf
        );
    }
private:
    std::string interface_name_;
    int snap_len_;
    bool promiscuous_;
    int timeout_ms_;
};