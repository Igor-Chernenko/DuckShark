# DuckShark

A Windows C++ packet sniffer built as a learning project. Captures live network traffic using Npcap/libpcap and parses Ethernet, IPv4, TCP, and UDP headers with a TUI-style console display.

## Features

- **Live packet capture** via Npcap on Windows
- **Layered protocol parsing**: Ethernet → IPv4 → TCP / UDP
- **TUI-style packet table** showing source/dest IPs, protocol, ports, and length
- **Packet detail inspector** — select any captured packet by ID to view full header breakdown

<img width="997" height="1350" alt="Screenshot 2026-06-05 120308" src="https://github.com/user-attachments/assets/300c03cf-6c0c-4c4f-936c-9b34c47f6b05" />

### Packet Flow

```
Network Link

Npcap captures a frame (raw bytes)

CaptureSession.NextPacket() → RawPacket { byte_vec }

PacketParser.ParsePacket(raw_packet)

ParsedPacket (carries whichever layers were parsed)
  
CaptureSession.AddPacket() → stored in PacketStorage with an ID

PacketTableRenderer prints a row  /  PacketDetailRenderer prints full details
```

## Prerequisites

- **Windows 10/11**
- **Visual Studio 2022** (v143 toolset, C++23)
- **[Npcap](https://npcap.com/)** installed (runtime)


## Goals: 
- Add multithreading (currently only 1 thread but this will involve a rehaul of implementation)
- storage into a file
- Add Embedded SQL parsing with postgres sql parser library
  
## Current Visual of arcitecture 
**Version 2**
<img width="1640" height="1437" alt="6298" src="https://github.com/user-attachments/assets/40754ce2-4cd4-488c-abcd-020be7d0d50f" />
(Capture config should be under capture session)

**Version 1**
<img width="1470" height="1201" alt="61047" src="https://github.com/user-attachments/assets/a7586a99-79c7-4543-a6ff-de80469a2ae3" />

