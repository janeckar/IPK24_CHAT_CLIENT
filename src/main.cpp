#include <iostream>
#include <unistd.h>
#include "../include/Str.h"
#include "../include/arg_parse.h"
#include "../include/Packet.h"
#include "../include/UDP/UDP_MSG_Packet.h"
#include "../include/UDP/UDP_Session.h"

#include <poll.h>
#include <sstream>
#include <string>
#include <queue>

using namespace std;

int main(int argc, char *argv[]) {
  // test body
//  string allLines;
//  struct pollfd pollFileDescriptors[1];
//  pollFileDescriptors[0].fd = STDIN_FILENO;
//  pollFileDescriptors[0].events = POLLIN;
//  queue<string> commands;
//  while(poll(pollFileDescriptors, 1, 25) >= 0){
//    if(pollFileDescriptors[0].revents & POLLERR){
//      cerr << "Error ocurred" << endl;
//    }
//    if(pollFileDescriptors[0].revents & POLLIN) {
//      if(pollFileDescriptors[0].revents & POLLHUP) {
//        cout << "Got here" << endl;
//        stringstream file;
//        const int bufferSize = 5;
//        char buffer[bufferSize];
//        do {
//          cin.read(buffer, bufferSize);
//          file.write(buffer, cin.gcount());
//        } while (cin.gcount() == bufferSize);
//        string strCommand;
//        while(getline(file, strCommand)){
//          commands.push(strCommand);
//        }
//        while(!commands.empty()){
//          cout << commands.front() << endl;
//          commands.pop();
//        }
//        return 2;
//      }
//      string line;
//      cout << "GetLine" << endl;
//      getline(cin, line);
//      if(cin.eof()){
//        pollFileDescriptors[0].events = POLLREMOVE;
//        cout << "EOF" << endl;
//      } else {
//        cerr << line << endl;
//      }
//    }
//  }
//
//  return 0;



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
