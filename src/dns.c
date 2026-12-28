#define _POSIX_C_SOURCE 200809L

#include "dns.h"

#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <stdio.h>
#include <sys/socket.h>

int dns_lookup(const char *domain) {
  struct addrinfo hints = {0};
  struct addrinfo *result = NULL;

  hints.ai_family = AF_UNSPEC;
  hints.ai_socktype = SOCK_STREAM;

  int status = getaddrinfo(domain, NULL, &hints, &result);

  if (status != 0) {
    fprintf(stderr, "DNS error: %s\n", gai_strerror(status));
    return 1;
  }

  if (result == NULL) {
    fprintf(stderr, "No addresses found\n");
    return 2;
  }

  int ipv4_count = 0;
  int ipv6_count = 0;

  printf("\nDNS lookup: %s\n\n", domain);
  printf("IPv4 addresses:\n");

  for (struct addrinfo *p = result; p != NULL; p = p->ai_next) {
    char ip[INET6_ADDRSTRLEN];

    if (p->ai_family == AF_INET) {
      struct sockaddr_in *ipv4 = (struct sockaddr_in *)p->ai_addr;

      if (inet_ntop(AF_INET, &ipv4->sin_addr, ip, sizeof(ip)) == NULL) {
        perror("inet_ntop");
        continue;
      }

      printf("  %s\n", ip);
      ipv4_count++;
    }
  }

  if (ipv4_count == 0) {
    printf("  No addresses found\n");
  }

  printf("\nIPv6 addresses:\n");

  for (struct addrinfo *p = result; p != NULL; p = p->ai_next) {
    char ip[INET6_ADDRSTRLEN];

    if (p->ai_family == AF_INET6) {
      struct sockaddr_in6 *ipv6 = (struct sockaddr_in6 *)p->ai_addr;

      if (inet_ntop(AF_INET6, &ipv6->sin6_addr, ip, sizeof(ip)) == NULL) {
        perror("inet_ntop");
        continue;
      }

      printf("  %s\n", ip);
      ipv6_count++;
    }
  }

  if (ipv6_count == 0) {
    printf("  No addresses found\n");
  }

  printf("\nTotal addresses: %d\n", ipv4_count + ipv6_count);

  freeaddrinfo(result);

  return 0;
}
