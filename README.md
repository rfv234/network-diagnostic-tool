# Network Diagnostic Tool

A command-line network diagnostic utility for Linux, written in C.

The project provides a collection of tools for checking network connectivity, resolving domain names, analyzing network routes, and inspecting network interfaces.

## Features

### DNS Lookup
- Resolve domain names into IPv4 and IPv6 addresses.
- Display resolved IP addresses.
- Handle DNS resolution errors.

### TCP Connection Test
- Check whether a remote host is reachable through a specified TCP port.
- Establish TCP connections using sockets.
- Measure connection time.
- Report connection errors and timeouts.

### Ping
- Check network connectivity using ICMP.
- Measure round-trip time (RTT).
- Calculate packet loss.
- Display minimum, maximum, and average latency.

### Network Interfaces
- Display available network interfaces.
- Show IP addresses and interface information.
- Inspect network interface status.

### Traceroute
- Trace the route to a destination host.
- Display intermediate network hops.
- Measure response times for each hop.

### Diagnostic Report
- Run multiple network diagnostic checks.
- Collect and summarize diagnostic results.
- Display a consolidated network report.

## Technologies

- C
- Linux
- POSIX networking API
- Berkeley sockets
- TCP/IP
- DNS
- ICMP
- GCC
- Make

## Requirements

- Linux operating system
- GCC compiler
- GNU Make

Some diagnostic operations may require additional privileges or Linux capabilities.

## Build

Clone the repository:

```bash
git clone git@github.com:rfv234/network-diagnostic-tool.git
cd network-diagnostic-tool
```

Build the project:

```bash
make
```

## Usage

Run the application:

```bash
./netdiag
```

Follow the instructions displayed by the program.

## Project Structure

```text
network-diagnostic-tool/
├── include/
│   ├── dns.h
│   ├── tcp.h
│   ├── ping.h
│   ├── interfaces.h
│   └── traceroute.h
├── src/
│   ├── main.c
│   ├── dns.c
│   ├── tcp.c
│   ├── ping.c
│   ├── interfaces.c
│   └── traceroute.c
├── Makefile
├── README.md
└── .gitignore
```

## Project Goals

The main goals of this project are:

- Practice systems programming in C.
- Understand Linux networking interfaces.
- Learn socket programming.
- Work with TCP/IP and DNS.
- Understand low-level network diagnostics.
- Develop modular and maintainable C code.

## License

This project is developed for educational purposes.
