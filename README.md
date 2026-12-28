# Network Diagnostic Tool

A Linux command-line network diagnostic utility written in C.

## Features

### DNS Lookup
- Resolve domain names into IP addresses.
- IPv4 and IPv6 support.
- Display all resolved addresses.
- Count resolved IP addresses.
- Handle DNS resolution errors.
- Validate user input.

## Requirements

- Linux
- GCC
- Make

## Build

```bash
git clone git@github.com:rfv234/network-diagnostic-tool.git
cd network-diagnostic-tool

make
```

## Usage

```bash
./netdiag
```

Enter a domain name when prompted.

## Project Structure

```text
network-diagnostic-tool/
├── include/
│   └── dns.h
├── src/
│   ├── main.c
│   └── dns.c
├── Makefile
└── README.md
```

## Technologies

- C
- POSIX networking API
- getaddrinfo()
- inet_ntop()
- GCC
- Make

## Development Status

DNS lookup module implemented.

Other diagnostic modules are planned.

