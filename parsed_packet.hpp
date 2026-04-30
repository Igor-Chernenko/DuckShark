#pragma once
#include "mac.hpp"

struct EthernetHeader{
	Mac dest_mac;
	Mac source_mac;
	EtherType ether_type;
};

struct Body {
	size_t start_index;
	size_t length;
};

class ParsedPacket {
public:
	explicit ParsedPacket(EthernetHeader ethernet_header, Body body) : header_(ethernet_header), body_(body){};

private:
	EthernetHeader header_;
	Body body_;
};