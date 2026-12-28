#include "dns.h"

#include <stdio.h>
#include <string.h>

int main() {
  char domain[256];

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

  printf("Domain: %s\n", domain);

  return dns_lookup(domain);
}
