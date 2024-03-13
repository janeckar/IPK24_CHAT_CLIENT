/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 12. 3. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#include <netdb.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <unistd.h>
#include "../../include/UDP/UDP_Transmission.h"
#include "../../include/Output.h"
#include "../../include/UDP/UDP_Session.h"

UDP_Transmission::UDP_Transmission(const ArgsClient & args, int sock_fd) {
  this->sockfd = sock_fd;
  this->server = args.server;
  this->udpRetransmissions = args.udp_retransmissions;
  buffer.reserve(MAX_PACKET_LENGHT);
}

void UDP_Transmission::SendPacket(const vector<unsigned char> & buff) {
  if (sendto(sockfd, buff.data(), buff.size(), 0, (struct sockaddr*) &server, sizeof(server)) == -1){
    close(sockfd);
    output::exitError("Sendto failed.");
  }
}

bool UDP_Transmission::ReceivePacket(){
  socklen_t length = sizeof(server);
  buffer.clear();
  buffer.resize(MAX_PACKET_LENGHT);
  ssize_t packet_length = recvfrom(sockfd, buffer.data(), buffer.size(), 0, (struct sockaddr*) &server, &length);
  if(packet_length == -1){
    return false;
  }
  buffer.resize(packet_length);
  return true;
}

bool UDP_Transmission::ReceivePacketCheckSrcPort() {
  socklen_t length = sizeof(server);
  buffer.clear();
  buffer.resize(MAX_PACKET_LENGHT);
  struct sockaddr_in src = server;
  ssize_t packet_length = recvfrom(sockfd, buffer.data(), buffer.size(), 0, (struct sockaddr*) &src, &length);
  if(packet_length == -1){
    return false;
  } else if(src.sin_addr.s_addr != server.sin_addr.s_addr
           || src.sin_port != server.sin_port){
    UDP_Session::PrintReceivedPacket(buffer);
    return false;
  }
  buffer.resize(packet_length);
  return true;
}

