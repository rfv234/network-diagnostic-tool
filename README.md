# Network Diagnostic Tool

A lightweight command-line network diagnostic utility written in C for Linux.

Network Diagnostic Tool helps users inspect network connectivity, resolve domain names, test connections, and troubleshoot common network issues.

## Features

- **DNS Lookup** — resolve domain names into IP addresses.
- **TCP Connection Test** — check connectivity to remote hosts.
- **Ping Test** — measure network latency and packet loss.
- **Traceroute** — inspect the network path to a destination.
- **Network Interface Information** — display local network configuration.
- **Network Report** — generate diagnostic reports.

## Technologies

- C (C17)
- Linux
- POSIX API
- TCP/IP
- DNS
- Make

## Project Structure

```text
network-diagnostic-tool/
├── src/
│   ├── main.c
│   ├── dns.c
│   ├── ping.c
│   ├── network.c
│   └── report.c
├── include/
├── tests/
├── Makefile
└── README.md
```

## Build

Clone the repository:

```bash
git clone git@github.com:rfv234/network-diagnostic-tool.git
cd network-diagnostic-tool
```

Compile:

```bash
make
```

Run:

```bash
./netdiag
```

## Platform

Linux

## License

MIT License
