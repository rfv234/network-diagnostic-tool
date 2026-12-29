#include "dns.h"
#include "tcp.h"

#include <stdio.h>
#include <string.h>

int main() {
  char domain[256];
  char port[6];

  printf("Enter domain: ");
  if (fgets(domain, sizeof(domain), stdin) == NULL)
    return 1;
  if (strchr(domain, '\n') == NULL) {
    fprintf(stderr, "Error: input is too long\n");
    return 1;
  }

  domain[strcspn(domain, "\n")] = '\0';

  if (domain[0] == '\0') {
    fprintf(stderr, "Error: domain cannot be empty!\n");
    return 1;
  }

  printf("Enter port: ");
  if (fgets(port, sizeof(port), stdin) == NULL)
    return 1;
  port[strcspn(port, "\n")] = '\0';

  return tcp_test(domain, port);
}
