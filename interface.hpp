#pragma once
#include <pcap.h>
#include <string>

class Interface {
public:
    explicit Interface(const pcap_if_t* device, size_t id) :
        name_(device->name ? device->name : ""),
        description_(device->description ? device->description : ""),
        flags_(device->flags),
        id_(id){};

    const std::string& name() const {
        return name_;
    }

    const std::string& description() const {
        return description_;
    }

    const size_t& id() const {
        return id_;
    }

    bpf_u_int32 flags() const {
        return flags_;
    }

private:
    size_t id_;
    std::string name_;
    std::string description_;
    bpf_u_int32 flags_;
};