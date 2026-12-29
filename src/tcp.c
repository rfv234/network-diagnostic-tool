#define _POSIX_C_SOURCE 200809L

#include "tcp.h"

#include <errno.h>
#include <fcntl.h>
#include <netdb.h>
#include <poll.h>
#include <stdio.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>

#define TCP_TIMEOUT 3000

int tcp_test(const char *host, const char *port) {
  struct addrinfo hints = {0};
  struct addrinfo *result = NULL;

  hints.ai_family = AF_UNSPEC;
  hints.ai_socktype = SOCK_STREAM;

  int status = getaddrinfo(host, port, &hints, &result);

  if (status != 0) {
    fprintf(stderr, "Address error: %s\n", gai_strerror(status));
    return 1;
  }

  for (struct addrinfo *p = result; p != NULL; p = p->ai_next) {

    // Создаём сокет
    int sockfd = socket(p->ai_family, p->ai_socktype, p->ai_protocol);

    if (sockfd == -1) {
      perror("socket");
      continue;
    }

    // Получаем текущие флаги сокета
    int flags = fcntl(sockfd, F_GETFL, 0);

    if (flags == -1) {
      perror("fcntl");
      close(sockfd);
      continue;
    }

    // Включаем неблокирующий режим
    if (fcntl(sockfd, F_SETFL, flags | O_NONBLOCK) == -1) {
      perror("fcntl");
      close(sockfd);
      continue;
    }

    // Начинаем измерение времени
    struct timespec start, end;

    if (clock_gettime(CLOCK_MONOTONIC, &start) == -1) {
      perror("clock_gettime");
      close(sockfd);
      freeaddrinfo(result);
      return 1;
    }

    // Пытаемся установить соединение
    int connect_status = connect(sockfd, p->ai_addr, p->ai_addrlen);

    if (connect_status == -1 && errno != EINPROGRESS) {
      perror("connect");
      close(sockfd);
      continue;
    }

    // Ожидаем завершения подключения
    struct pollfd pfd = {.fd = sockfd, .events = POLLOUT};

    status = poll(&pfd, 1, TCP_TIMEOUT);

    if (status == -1) {
      if (errno == EINTR) {
        fprintf(stderr, "poll interrupted\n");
      } else {
        perror("poll");
      }

      close(sockfd);
      continue;
    }

    if (status == 0) {
      fprintf(stderr, "Connection timeout\n");
      close(sockfd);
      continue;
    }

    // Проверяем результат подключения
    int error = 0;
    socklen_t error_len = sizeof(error);

    if (getsockopt(sockfd, SOL_SOCKET, SO_ERROR, &error, &error_len) == -1) {
      perror("getsockopt");
      close(sockfd);
      continue;
    }

    if (error != 0) {
      errno = error;
      perror("connect");
      close(sockfd);
      continue;
    }

    // Завершаем измерение времени
    if (clock_gettime(CLOCK_MONOTONIC, &end) == -1) {
      perror("clock_gettime");
      close(sockfd);
      freeaddrinfo(result);
      return 1;
    }

    double elapsed = (end.tv_sec - start.tv_sec) * 1000.0 +
                     (end.tv_nsec - start.tv_nsec) / 1000000.0;

    printf("\nTCP connection successful: %s:%s\n", host, port);
    printf("Connection time: %.2f ms\n", elapsed);

    close(sockfd);
    freeaddrinfo(result);

    return 0;
  }

  freeaddrinfo(result);

  fprintf(stderr, "TCP connection failed\n");

  return 1;
}
