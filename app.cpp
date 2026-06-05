
#include "interface_manager.hpp"
#include "capture_config.hpp"
#include "capture_session.hpp"
#include "packet_parser.hpp"
#include "packet_table_renderer.hpp"
#include "packet_detail_renderer.hpp"
#include <iostream>
#include <iomanip>
#include <conio.h>
#include <thread>
#include <chrono>
#include <optional>
#include <string>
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

	//start monitoring — display the TUI packet table
	std::cout << "\nMonitoring started ... press 'q' to quit\n\n";

	PacketParser parser;
	PacketTableRenderer table_renderer;
	table_renderer.PrintHeader();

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

			// Display the packet as a row in the live table
			PacketSummary summary = session.GetPacket(session.GetCount() - 1).Summary();
			table_renderer.PrintRow(summary);
		}

		std::this_thread::sleep_for(std::chrono::milliseconds(100));
	}

	//provide stats
	std::cout << "\nCaptured " << session.GetCount() << " packets.\n";

	//Enter packet ID to get more information about a packet
	PacketDetailRenderer detail_renderer;
	std::string input;

	while (true) {
		std::cout << "\nEnter packet ID for details (or 'q' to quit): ";
		std::cin >> input;

		if (input == "q" || input == "Q") {
			break;
		}

		try {
			size_t packet_id = std::stoull(input);
			auto maybe_packet = session.GetStorage().TryGetPacket(packet_id);
			if (maybe_packet.has_value()) {
				detail_renderer.PrintDetail(maybe_packet->get());
			}
			else {
				std::cout << "No packet with ID " << packet_id
				          << ". Valid range: 0-" << session.GetCount() - 1 << "\n";
			}
		}
		catch (const std::exception&) {
			std::cout << "Invalid input. Enter a number or 'q'.\n";
		}
	}

	return 0;
}