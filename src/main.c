#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>

int main() {
  // DNS Lookup
  char domain[256];

  printf("Enter domain: ");
  if (fgets(domain, sizeof(domain), stdin) == NULL)
    return 1;

  domain[strcspn(domain, "\n")] = '\0';

  printf("Domain: %s\n", domain);

  struct addrinfo hints = {0};
  struct addrinfo *result = NULL;

  hints.ai_family = AF_INET;
  hints.ai_socktype = SOCK_STREAM;

  int status = getaddrinfo(domain, NULL, &hints, &result);
  if (status != 0) {
    fprintf(stderr, "Error: %s\n", gai_strerror(status));
    return 1;
  }

  for (struct addrinfo *p = result; p != NULL; p = p->ai_next) {

    struct sockaddr_in *ipv4 = (struct sockaddr_in *)p->ai_addr;
    char ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &ipv4->sin_addr, ip, sizeof(ip));

    printf("IP: %s\n", ip);
  }
  freeaddrinfo(result);

  return 0;
}
