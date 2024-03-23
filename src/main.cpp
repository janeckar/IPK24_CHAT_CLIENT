#include <iostream>
#include <unistd.h>
#include <csignal>
#include "../include/Str.h"
#include "../include/helpful_functions.h"
#include "../include/Packet.h"
#include "../include/UDP/UDP_MSG_Packet.h"
#include "../include/UDP/UDP_Session.h"
#include "../include/Str.h"

using namespace std;
bool wasSigint = false;

int main(int argc, char *argv[]) {
  // test
  string line = "HELLO WORLD  jak se mas \r\n\n";
  int index = 0;
  string word;
  while(index < line.length()) {
    word = str::readWordOrCRLF(line, index);
    std::cout << "'" << str::replaceSChar(word) << "'" << std::endl;
    if(word.empty())
      break;
  }
  return 0;

  // main body
  signal(SIGINT, signalHandler);

  ArgsClient args;
  args = parse_args(argc, argv);
  int sock = connectClientSocket(args);

  if(args.socketType == SOCK_DGRAM){ // UDP protocol
    UDP_Session::Start(args, sock);
  }
  else{ // TCP protocol

  }

  close(sock);

  return 0;

  UDP_MSG_Packet packet(9, "Temeraire", "Welcome in our intro");
  packet.PrintPacket();
  cout << "Type: " << Packet::type_str.at(Packet::Type::MSG) << " id: "
       << packet.GetMsgId() << " name: " << packet.GetDislayName() << " msg: "
       << packet.GetMsgContents() << endl;
  packet.WritePacketContent();



  // Do something with parsed options...
  // For example:
  std::cout << "Transport protocol: " << args.socketType << std::endl;
  std::cout << "Server address: " << args.hostname_ipaddress << std::endl;
  std::cout << "Server port: " << ntohs(args.server.sin_port) << std::endl;
  std::cout << "UDP timeout: " << args.udp_timeout << std::endl;
  std::cout << "UDP retransmissions: " << args.udp_retransmissions << std::endl;

  return 0;
}
