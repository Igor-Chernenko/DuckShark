#pragma once
#include "interface.hpp"
#include <vector>
#include <pcap.h>
#include <string>
#include <map>

class InterfaceManager {
public: 
	void CollectInterfaces();
	void AddInterface(const Interface& new_interface) { interfaces_.push_back(new_interface); }
	std::vector<Interface> GetInterfaces() const { return interfaces_; }
	const size_t DeviceCount() const { return device_count_; }
	
	~InterfaceManager() {
		pcap_freealldevs(alldevs_);
	}
private:
	char errbuff_[PCAP_ERRBUF_SIZE];
	std::vector<Interface> interfaces_;
	pcap_if_t* alldevs_;
	size_t device_count_ = 0;
};