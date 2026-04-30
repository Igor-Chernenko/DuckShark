
#include "interface_manager.hpp"
#include "capture_config.hpp"
#include "capture_session.hpp"
#include "packet_parser.hpp"
#include <iostream>
#include <iomanip>
#include <conio.h>
#include <thread>
#include <chrono>
#include <optional>
#include "app.hpp"

int App(){
	//provide list of interfaces
	InterfaceManager interface_manager;
	interface_manager.CollectInterfaces();

	std::vector<Interface> interfaces = interface_manager.GetInterfaces();
	std::cout << interface_manager.DeviceCount() << " Devices found: \n";
	for (Interface it : interfaces) {
		std::cout << "Name: " << it.name() << '\n';
		std::cout << "Description: " << it.description() << '\n';
		std::cout << "ID: " << it.id() << "\n\n";
	}

	//select an interface
	int chosen_device;
	std::cout << "Choose device by Id, 0-" << interfaces.size() - 1 << ":\n";
	std::cin >> chosen_device;

	//ask for configurations
	std::cout << "\nKeeping configurations standard\n";
	CaptureConfig config(interfaces[chosen_device].name());
	CaptureSession session(config);


	//start monitoring
	std::cout << "Monitoring started ... press q to quit\n";
	std::cout << "|" << std::setw(19) << "destination Mac";
	std::cout << "|" << std::setw(19) << "Source Mac";
	std::cout << "|" << std::setw(19) << "EtherType" << "|\n";

	std::cout << "|" << std::setw(19) << std::setfill('-') << "";
	std::cout << "|" << std::setw(19) << std::setfill('-') << "";
	std::cout << "|" << std::setw(19) << std::setfill('-') << "" << "|\n" << std::setfill(' ');

	PacketParser parser;
	while (true) {
		if (_kbhit()) {
			char key = _getch();
			if (key == 'q' || key == 'Q') {
				std::cout << "\nMonitoring stopped.\n";
				break;
			}
		}
		std::optional<RawPacket> new_raw_packet = session.NextPacket();
		if (new_raw_packet.has_value()) {
			ParsedPacket new_parsed_packet = parser.ParsePacket(new_raw_packet.value());
			session.AddPacket(new_parsed_packet);

			EthernetHeader header = new_parsed_packet.Header();

			std::string ethertype_string;
			switch (header.ether_type) {
				case EtherType::UnknownType:
					ethertype_string = "unkown";
					break;
				case EtherType::ARP:
					ethertype_string = "ARP";
					break;
				case EtherType::IPv4:
					ethertype_string = "IPv4";
					break;
				case EtherType::IPv6:
					ethertype_string = "IPv6";
					break;
			}

			std::cout << "|" << std::setw(19) << header.dest_mac.GetMacString();
			std::cout << "|" << std::setw(19) << header.source_mac.GetMacString();
			std::cout << "|" << std::setw(19) << ethertype_string << "|\n";

		}
		else {
			std::cout << "no value, probably timeout\n";
		}

		std::this_thread::sleep_for(std::chrono::milliseconds(100));
	}
	return 0;


	//provide stats and packets



	//Enter packet ID to get more information about a packet


}