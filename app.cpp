
#include "interface_manager.hpp"
#include <iostream>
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
	return 0;

	//select an interface


	//ask for configurations


	//start monitoring



	//provide stats and packets



	//Enter packet ID to get more information about a packet


}