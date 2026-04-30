#include "interface_manager.hpp"
#include "interface.hpp"

void InterfaceManager::CollectInterfaces(){
	pcap_findalldevs(&alldevs_, errbuff_);
	size_t id_counter = 0;
	for (auto device_it = alldevs_; device_it != nullptr; device_it = device_it->next) {
		AddInterface(Interface(device_it, id_counter));
		id_counter++;
	}
	device_count_ = id_counter;
}