/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 8. 3. 2024                 *
 * * * * * * * * * * * * * * * * * * * */

#include <iostream>
#include "../../include/UDP/UDP_Session.h"
#include "../../include/arg_parse.h"
#include "../../include/Command.h"

using namespace std;

void UDP_Session::Start(ArgsClient args, int sockfd) {
  setSocketTimeout(args, sockfd);
  Command cmd = WaitForCommand();
  char* buf[100];
  sockaddr server = args.udp_server;
  if (sendto(sockfd, buf, 10, 0, &server, sizeof(args.udp_server)) == -1){
    cerr << "Sendto failed." << endl;
  }
}