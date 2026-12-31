#define _POSIX_C_SOURCE 200112L

#include "ping.h"

#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

static uint16_t checksum(const void *data, size_t length) {
  const uint8_t *bytes = data;
  uint32_t sum = 0;

  while (length >= 2) {
    sum += ((uint16_t)bytes[0] << 8) | bytes[1];

    bytes += 2;
    length -= 2;
  }

  if (length == 1) {
    sum += (uint16_t)bytes[0] << 8;
  }

  while (sum >> 16) {
    sum = (sum & 0xFFFF) + (sum >> 16);
  }

  return (uint16_t)~sum;
}

static void create_packet(uint8_t *packet) {
  memset(packet, 0, 8);

  packet[0] = 8;
  packet[1] = 0;

  uint16_t id = htons((uint16_t)getpid());
  uint16_t sequence = htons(1);

  memcpy(packet + 4, &id, sizeof(id));
  memcpy(packet + 6, &sequence, sizeof(sequence));

  uint16_t sum = checksum(packet, 8);

  packet[2] = (uint8_t)(sum >> 8);
  packet[3] = (uint8_t)(sum & 0xFF);
}

static int create_socket(void) {
  int sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);

  if (sockfd == -1) {
    perror("socket");
    return -1;
  }

  return sockfd;
}

static int resolve_host(const char *host, struct sockaddr_in *address) {
  struct addrinfo hints = {0};
  struct addrinfo *result;

  hints.ai_family = AF_INET;
  hints.ai_socktype = SOCK_RAW;

  int status = getaddrinfo(host, NULL, &hints, &result);

  if (status != 0) {
    fprintf(stderr, "DNS error: %s\n", gai_strerror(status));
    return -1;
  }

  *address = *(struct sockaddr_in *)result->ai_addr;

  freeaddrinfo(result);

  return 0;
}

int ping_test(const char *host) {
  int sockfd = create_socket();

  if (sockfd == -1)
    return -1;

  struct sockaddr_in destination = {0};

  if (resolve_host(host, &destination) == -1) {
    close(sockfd);
    return -1;
  }

  uint8_t packet[8];

  create_packet(packet);

  ssize_t sent = sendto(sockfd, packet, sizeof(packet), 0,
                        (struct sockaddr *)&destination, sizeof(destination));

  if (sent == -1) {
    perror("sendto");
    close(sockfd);
    return -1;
  }

  close(sockfd);

  return 0;
}
