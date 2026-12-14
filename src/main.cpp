#include "utils.h"
#include <arpa/inet.h>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <netdb.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

Writer w;

void createResponse(char *request) {

  // 2. Message header

  Header mh{};

  char *reqHeader = request + 4;

  memcpy(&mh.request_api_key, reqHeader, 2);
  mh.request_api_key = ntohs(mh.request_api_key);

  memcpy(&mh.request_api_version, reqHeader + 2, 2);
  mh.request_api_version = ntohs(mh.request_api_version);

  memcpy(&mh.correlation_id, reqHeader + 4, 4);

  w.len = 0; // reset
  // 1. Message size (placeholder, will replace with actual value)
  put32(w, 0);

  putHeader(mh, w);
  putBody(mh, request, w);
  putSize(mh, w);
}

int main(int argc, char *argv[]) {
  // Disable output buffering
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;

  int server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd < 0) {
    std::cerr << "Failed to create server socket: " << std::endl;
    return 1;
  }

  // Since the tester restarts your program quite often, setting SO_REUSEADDR
  // ensures that we don't run into 'Address already in use' errors
  int reuse = 1;
  if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) <
      0) {
    close(server_fd);
    std::cerr << "setsockopt failed: " << std::endl;
    return 1;
  }

  struct sockaddr_in server_addr{};
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(9092);

  if (bind(server_fd, reinterpret_cast<struct sockaddr *>(&server_addr),
           sizeof(server_addr)) != 0) {
    close(server_fd);
    std::cerr << "Failed to bind to port 9092" << std::endl;
    return 1;
  }

  int connection_backlog = 5;
  if (listen(server_fd, connection_backlog) != 0) {
    close(server_fd);
    std::cerr << "listen failed" << std::endl;
    return 1;
  }

  std::cout << "Waiting for a client to connect...\n";

  struct sockaddr_in client_addr{};
  socklen_t client_addr_len = sizeof(client_addr);

  // You can use print statements as follows for debugging, they'll be visible
  // when running tests.
  std::cerr << "Logs from your program will appear here!\n";

  // TODO: Uncomment the code below to pass the first stage
  //
  int client_fd =
      accept(server_fd, reinterpret_cast<struct sockaddr *>(&client_addr),
             &client_addr_len);
  std::cout << "Client connected\n";

  char buffer[1024];

  recv(client_fd, buffer, 12, 0);

  uint32_t requestId;

  memcpy(&requestId, buffer + 8, 4);

  createResponse(buffer);
  send(client_fd, &w.buff, w.len, 0);

  close(client_fd);
  std::cout << "Message received";
  close(server_fd);
  return 0;
}
