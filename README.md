# DuckShark 🦈

A Windows C++ packet sniffer built as a learning project. Captures live network traffic using Npcap/libpcap and parses Ethernet, IPv4, TCP, and UDP headers with a TUI-style console display.

## Features

- **Live packet capture** via Npcap on Windows
- **Layered protocol parsing**: Ethernet → IPv4 → TCP / UDP
- **TUI-style packet table** showing source/dest IPs, protocol, ports, and length
- **Packet detail inspector** — select any captured packet by ID to view full header breakdown
- **Modular architecture** — each protocol parser is its own class, easy to extend

## Architecture

**Modular Layered Monolith with a Lightweight Packet Parsing Pipeline**

```
┌─────────────────────────────────────────────────────────────────┐
│  APP                                                            │
│                                                                 │
│  ┌──────────────────────────────────────┐  ┌──────────────────┐ │
│  │  CaptureSession                      │  │ InterfaceManager │ │
│  │  ┌────────────────────────────────┐  │  │  ┌───────────┐  │ │
│  │  │  PacketStorage                 │  │  │  │ Interface │  │ │
│  │  │  ┌──────────────────────────┐  │  │  │  ├───────────┤  │ │
│  │  │  │  ParsedPacket            │  │  │  │  │ Interface │  │ │
│  │  │  │  ├─ EthernetHeader       │  │  │  │  ├───────────┤  │ │
│  │  │  │  ├─ Ipv4Header?          │  │  │  │  │ Interface │  │ │
│  │  │  │  ├─ TcpHeader?           │  │  │  │  └───────────┘  │ │
│  │  │  │  └─ UdpHeader?           │  │  │  └──────────────────┘ │
│  │  │  ├──────────────────────────┤  │  │                       │
│  │  │  │  ParsedPacket            │  │  │  ┌──────────────────┐ │
│  │  │  │  ├─ ...                  │  │  │  │  CaptureConfig   │ │
│  │  │  └──────────────────────────┘  │  │  └──────────────────┘ │
│  │  └────────────────────────────────┘  │                       │
│  └──────────────────────────────────────┘                       │
│                                                                 │
│  ┌──────────────────┐  ┌────────────────┐  ┌──────────────────┐ │
│  │  PacketParser     │  │ TableRenderer  │  │ DetailRenderer   │ │
│  │  ├─EthernetParser │  │ (live table)   │  │ (inspect packet) │ │
│  │  ├─Ipv4Parser     │  └────────────────┘  └──────────────────┘ │
│  │  ├─TcpParser      │                                          │
│  │  └─UdpParser      │                                          │
│  └──────────────────┘                                           │
└─────────────────────────────────────────────────────────────────┘
```

### Packet Flow

```
Network wire
    │
    ▼
Npcap captures a frame (raw bytes)
    │
    ▼
CaptureSession.NextPacket() → RawPacket { byte_vec }
    │
    ▼
PacketParser.ParsePacket(raw_packet)
    ├── EthernetParser → EthernetHeader (MAC addresses + EtherType)
    ├── Ipv4Parser     → Ipv4Header?    (IPs, TTL, protocol)
    ├── TcpParser      → TcpHeader?     (ports, flags, seq/ack)
    └── UdpParser      → UdpHeader?     (ports, length)
    │
    ▼
ParsedPacket (carries whichever layers were parsed)
    │
    ▼
CaptureSession.AddPacket() → stored in PacketStorage with an ID
    │
    ▼
PacketTableRenderer prints a row  /  PacketDetailRenderer prints full details
```

## Prerequisites

- **Windows 10/11**
- **Visual Studio 2022** (v143 toolset, C++23)
- **[Npcap](https://npcap.com/)** installed (runtime)
- **[Npcap SDK](https://npcap.com/#download)** extracted to `C:\Npcap-SDK\`

## Building

1. Open `DuckShark.sln` in Visual Studio
2. Select **Debug | x64** configuration
3. Build → Build Solution (Ctrl+Shift+B)

## Running

> **Must run as Administrator** (Npcap requires elevated privileges to capture packets)

```
1. Launch the executable
2. Choose a network interface by ID
3. Watch live packets scroll in the table
4. Press 'q' to stop capture
5. Enter a packet ID to inspect its full details
6. Enter 'q' again to exit
```

## Project Structure

```
DuckShark/
│
├── main.cpp                    # Entry point → calls App()
├── app.cpp / app.hpp           # Application orchestrator
│
├── Capture Layer
│   ├── interface.hpp           # Network interface wrapper
│   ├── interface_manager.*     # Discovers available interfaces
│   ├── capture_config.hpp      # Npcap session configuration
│   └── capture_session.*       # Raw packet capture + PacketStorage
│
├── Domain Layer (headers only)
│   ├── mac.hpp                 # MAC address value object + EtherType enum
│   ├── ethernet_header.hpp     # Ethernet frame header struct
│   ├── ipv4_header.hpp         # IPv4 header struct + IpProtocol enum
│   ├── tcp_header.hpp          # TCP header struct + flag helpers
│   ├── udp_header.hpp          # UDP header struct
│   ├── parsed_packet.hpp       # Composite packet with optional layers
│   ├── packet_summary.hpp      # Flat struct for table display
│   └── packet_storage.hpp      # In-memory packet store with ID lookup
│
├── Parsing Layer
│   ├── packet_parser.*         # Pipeline entry point
│   ├── ethernet_parser.*       # Ethernet header parser
│   ├── ipv4_parser.*           # IPv4 header parser
│   ├── tcp_parser.*            # TCP header parser
│   └── udp_parser.*            # UDP header parser
│
└── Presentation Layer
    ├── packet_table_renderer.* # Live console table
    └── packet_detail_renderer.*# Per-packet detail view
```

## Limitations

- IPv6 EtherType is detected but not parsed
- No application-layer parsing (HTTP, DNS, TLS)
- No BPF capture filters
- No PCAP file import/export
- Single-threaded capture loop

## License

This is a student learning project.
