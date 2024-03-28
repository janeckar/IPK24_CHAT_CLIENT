/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 27. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#include <iostream>
#include <unistd.h>
#include <csignal>
#include "../include/Str.h"
#include "../include/helpful_functions.h"
#include "../include/Packet.h"
#include "../include/UDP/UDP_MSG_Packet.h"
#include "../include/UDP/UDP_Session.h"
#include "../include/TCP/TCP_Session.h"

using namespace std;
bool wasSigint = false;

int main(int argc, char *argv[]) {
  // main body
  signal(SIGINT, signalHandler);

  Args args;
  args = parse_client_args(argc, argv);
  int sock = connectClientSocket(args);

  if(args.socketType == SOCK_DGRAM){ // UDP protocol
    UDP_Session::Start(args, sock);
  }
  else{ // TCP protocol
    TCP_Session::Start(sock);
  }

  close(sock);

  return 0;
}
