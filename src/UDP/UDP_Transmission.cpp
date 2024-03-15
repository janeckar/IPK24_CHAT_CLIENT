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

const string filename = "UDP_Transmission.c";

UDP_Transmission::UDP_Transmission(const ArgsClient & args, int sock_fd) {
  this->sockfd = sock_fd;
  this->server = args.server;
  this->serverOld = args.server;
  this->udpRetransmissions = args.udp_retransmissions;
  buffer.reserve(MAX_PACKET_LENGHT);
}

void UDP_Transmission::SendPacket(const vector<unsigned char> & buff) {
  if (sendto(sockfd, buff.data(), buff.size(), 0, (struct sockaddr*) &server, sizeof(server)) == -1){
    close(sockfd);
    output::exitError("Sendto failed.");
  }
  output::dbgError(inet_ntoa(server.sin_addr));
}

bool UDP_Transmission::ReceivePacket(){
  socklen_t length = sizeof(server);
  serverOld = server; // saves state of server
  buffer.clear();
  buffer.resize(MAX_PACKET_LENGHT);
  ssize_t packet_length = recvfrom(sockfd, buffer.data(), buffer.size(), 0, (struct sockaddr*) &server, &length);
  if(packet_length == -1){
    output::dbgError("revcfrom failed in " + filename);
    return false;
  }
  UDP_Session::PrintReceivedPacket(buffer);
  if(server.sin_addr.s_addr != serverOld.sin_addr.s_addr){
    output::dbgError("received packet with other server address than specified in " + filename);
    server = serverOld;
    return false;
  }
  buffer.resize(packet_length);
  return true;
}

bool UDP_Transmission::CheckSrcPort() {
  if(serverOld.sin_port != server.sin_port){
    server = serverOld;
    return false;
  }
  return true;
}

bool UDP_Transmission::CheckDefaultServerSrcPort() {
  bool result = server.sin_port == htons(IPK24CHAT_SERVER_PORT);
  server = serverOld;
  return result;
}

bool UDP_Transmission::ReceivePacketCheckSrcPort() {
  if(!ReceivePacket()){
    return false;
  }
  if(!CheckSrcPort()){
    return false;
  }
  return true;
}