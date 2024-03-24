/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 8. 3. 2024                 *
 * * * * * * * * * * * * * * * * * * * */

#include <poll.h>
#include "../../include/TCP/TCP_Session.h"
#include "../../include/TCP/TCP_Packet.h"
#include "../../include/TCP/TCP_Transmission.h"
#include "../../include/Command.h"
#include "../../include/IO.h"

void TCP_Session::Start(int sockfd) {
  TCP_Session session;
  TCP_Packet sentPacket;
  TCP_Transmission transmission(sockfd);
  TCP_Session::State sessionState;
  Command cmds;
  int pollResult;
  int pollSize = NUM_OF_FILE_DESCRIPTORS;
  pollfd pollFDs[NUM_OF_FILE_DESCRIPTORS] = {{.fd = STDIN_FILENO, .events = POLLIN},
                                             {.fd = sockfd, .events = POLLIN}};
  while((sessionState = session.GetState()) != end){
    pollResult = poll(pollFDs, pollSize, -1);
    if(wasSigint){
      session.SetState(bye);
      sentPacket.SetBye();
      transmission.SendPacket(sentPacket);
      continue;
    }
    if(pollResult == -1){
      close(sockfd);
      io::exitInternalError("poll failed.");
    }
    if(pollResult == 0){ // timeout (what could it be if there will be
      // todo probably choose some timeout or it will block even if i could still have some messages or first tes for availability of already received messages
    } else {
      if(pollFDs[0].revents == POLLIN){
        if(pollFDs[0].revents == POLLHUP){ // read input from file (pipe)

        } else { // read input from user

        }
      }
      if(pollFDs[1].revents == POLLIN){

      }
    }
  }
}
