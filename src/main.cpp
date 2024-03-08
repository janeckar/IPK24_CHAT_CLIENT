#include <iostream>
#include <cstring>
#include <unistd.h>
#include <getopt.h>
#include "../include/Str.h"
#include "../include/arg_parse.h"
#include "../include/Packet.h"
#include "../include/UDP/UDP_MSG_Packet.h"

using namespace std;

int main(int argc, char *argv[]) {
  std::string hello = "Hello World!";
  cout << str::toUpper(hello) << endl;
  cout << sizeof(long) << endl;
  UDP_MSG_Packet packet(9, "Temeraire", "Welcome in our intro");
  packet.PrintPacket();
  cout << "Type: " << Packet::type_str.at(Packet::Type::MSG) << " id: "
       << packet.msg_id << " name: " << packet.display_name << " msg: "
       << packet.msg_contents << endl;
  packet.WritePacketContent();

  ArgsClient args;
  args = parse_args(argc, argv);
  int sock = connectClientSocket(args);

  close(sock);
  //TODO server adress needs to be converted to ipv4 adress from hostname



  // Do something with parsed options...
  // For example:
  std::cout << "Transport protocol: " << args.socketType << std::endl;
  std::cout << "Server address: " << args.hostname_ipaddress << std::endl;
  std::cout << "Server port: " << args.server_port << std::endl;
  std::cout << "UDP timeout: " << args.udp_timeout << std::endl;
  std::cout << "UDP retransmissions: " << args.udp_retransmissions << std::endl;

  return 0;





  return 0;
}
