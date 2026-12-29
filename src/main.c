#include "dns.h"
#include "tcp.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int read_input(const char *prompt, char *buffer, size_t size) {
  printf("%s", prompt);

  if (fgets(buffer, size, stdin) == NULL) {
    return 1;
  }

  char *newline = strchr(buffer, '\n');

  if (newline == NULL) {
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF) {
    }

    fprintf(stderr, "Error: input is too long\n");
    return 1;
  }

  *newline = '\0';

  if (buffer[0] == '\0') {
    fprintf(stderr, "Error: input cannot be empty\n");
    return 1;
  }

  return 0;
}

int validate_port(const char *port) {
  if (port[0] == '\0') {
    return 0;
  }

  for (int i = 0; port[i] != '\0'; i++) {
    if (port[i] < '0' || port[i] > '9') {
      return 0;
    }
  }

  errno = 0;
  char *end;
  long value = strtol(port, &end, 10);

  if (errno != 0 || *end != '\0') {
    return 0;
  }

  return value >= 1 && value <= 65535;
}

int main(void) {
  char choice[16];
  char domain[256];
  char port[16];

  printf("================================\n");
  printf("      NETWORK DIAGNOSTIC TOOL\n");
  printf("================================\n\n");

  printf("1. DNS Lookup\n");
  printf("2. TCP Connection Test\n");
  printf("0. Exit\n\n");

  if (read_input("Select option: ", choice, sizeof(choice)) != 0) {
    return 1;
  }

  if (strcmp(choice, "0") == 0) {
    printf("Goodbye!\n");
    return 0;
  }

  if (strcmp(choice, "1") != 0 && strcmp(choice, "2") != 0) {
    fprintf(stderr, "Error: invalid option\n");
    return 1;
  }

  if (read_input("Enter domain: ", domain, sizeof(domain)) != 0) {
    return 1;
  }

  if (strcmp(choice, "1") == 0) {
    return dns_lookup(domain);
  }

  if (read_input("Enter port: ", port, sizeof(port)) != 0) {
    return 1;
  }

  if (!validate_port(port)) {
    fprintf(stderr, "Error: port must be between 1 and 65535\n");
    return 1;
  }

  return tcp_test(domain, port);
}
