#include <arpa/inet.h>
#include <err.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h> // Added for close()

void browser_check_robot(char *data) {
  if (strstr(data, "robots.txt") != NULL) {
    printf("there is a txt file\n");
  } else {
    printf("No robot_txt found on site.\n");
  }
}

int main() {
  int network_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (network_socket == -1) {
    err(EXIT_FAILURE, "socket creation failed");
  }

  struct sockaddr_in server_address;
  server_address.sin_family = AF_INET;
  server_address.sin_port = htons(8000);
  server_address.sin_addr.s_addr = inet_addr("127.0.0.1");

  printf("Socket created. Attempting connection...\n");

  int connection_status =
      connect(network_socket, (struct sockaddr *)&server_address,
              sizeof(server_address));

  if (connection_status == -1) {
    perror("connection failed");
  } else {
    printf("connection to the site successful\n");

    // Move communication INSIDE here so it only happens on success
    char *message = "GET / HTTP/1.1\r\nHost: 127.0.0.1\r\n\r\n";
    send(network_socket, message, strlen(message), 0);

    char response[4096];
    int size = recv(network_socket, response, sizeof(response) - 1, 0);

    int size2 =
        recv(network_socket, response + size, sizeof(response) - size - 1, 0);

    if (size > 0) {
      response[size + size2] = '\0';
      printf("--- DEBUG START ---\n%s\n--- DEBUG END ---\n", response);
      browser_check_robot(response);
    }

    close(network_socket); // Properly close the connection
  }

  return 0;
}
