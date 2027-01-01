#include <netinet/in.h>
#include <sys/socket.h>
#include <iostream>
#include <format>
#include <cstring>
#include <arpa/inet.h>
#include <netdb.h>

int main(int argc, char *argv[]) {
  addrinfo hints, *res, *p;
  int status;
  char ipstr[INET6_ADDRSTRLEN];

  if (argc != 2) {
    std::cerr << std::format("usage: showip hostname\n");
    return 1;
  }

  char *hostname = argv[1];
  
  memset(&hints, 0, sizeof(hints));
  hints.ai_family = AF_UNSPEC;
  hints.ai_socktype = SOCK_STREAM;

  // get ready to connect
  if ((status = getaddrinfo(hostname, "3490", &hints, &res)) != 0) {
    std::cerr << "getaddrinfo: " << gai_strerror(status) << '\n';
    return 2;
  }

  std::cout << std::format("IP addresses for {}:\n\n", hostname);

  for (p = res; p != nullptr; p = p->ai_next) {
    void *addr;
    const char *ipver;
    sockaddr_in *ipv4;
    sockaddr_in6 *ipv6;
    
    if (p->ai_family == AF_INET) { // IPv4
      ipv4 = (sockaddr_in *) p->ai_addr;
      addr = &(ipv4->sin_addr);
      ipver = "IPv4";
    } else { // IPv6
      ipv6 = (sockaddr_in6 *) p->ai_addr;
      addr = &(ipv6->sin6_addr);
      ipver = "IPv6";
    }

    // convert IP from network order bytes to string
    inet_ntop(p->ai_family, addr, ipstr, sizeof ipstr);
    std::cout << std::format("  {}: {}\n", ipver, ipstr);
  }

  // free the linked list
  freeaddrinfo(res);

  return 0;
}
