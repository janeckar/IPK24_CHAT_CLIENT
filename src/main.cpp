#include <iostream>
#include <unistd.h>
#include "../include/Str.h"
#include "../include/arg_parse.h"
#include "../include/Packet.h"
#include "../include/UDP/UDP_MSG_Packet.h"
#include "../include/UDP/UDP_Session.h"

using namespace std;

int main(int argc, char *argv[]) {
  string hello = "helloworld";
  vector<unsigned char> buff;
  buff.resize(10);
  std::copy(hello.begin(), hello.end(), buff.begin());
  buff.push_back('\0');
  unsigned char* buffptr = buff.data();
  cout << buffptr;
  buff.resize(16);
  buff.clear();
  buff.resize(10);
  cout << buffptr << " " << buff.size() << endl;

  string str;
  str.reserve(10);
  str.resize(10);
  str.append("s");
  cout << str << "/" << endl;
  str.clear();
  str = "helloWorld";
  cout << str << "/" << endl;
  str.resize(5);
  cout << str << "/" << endl;






  // main body
  ArgsClient args;
  args = parse_args(argc, argv);
  int sock = connectClientSocket(args);

  if(args.socketType == SOCK_DGRAM){ // UDP protocol
    UDP_Session::Start(args, sock);
  }
  else{ // TCP protocol

  }

  close(sock);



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
