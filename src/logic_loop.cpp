/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 28. 3. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#include <set>
#include <poll.h>
#include "../include/logic_loop.h"
#include "../include/helpful_functions.h"
#include "../include/UDP/UDP_Transmission.h"
#include "../include/UDP/UDP_Session.h"
#include "../include/UDP/UDP_DemoServer_Session.h"
#include "../include/Command.h"
#include "../include/Command_Test.h"
#include "../include/IO.h"
#include "../include/TCP/TCP_Packet.h"
#include "../include/TCP/TCP_Session.h"

void UDP_Client_loop(Args args, int sockfd) {
  setSocketTimeout(args, sockfd);
  UDP_Transmission transmission(args, sockfd);
  UDP_Session session;
  Command cmds;
  int pollResult;
  int pollSize = NUM_OF_FILE_DESCRIPTORS;
  pollfd pollFds[NUM_OF_FILE_DESCRIPTORS] = {{.fd = STDIN_FILENO, .events = POLLIN},
                                             {.fd = sockfd, .events = POLLIN}};
  pollfd* pollFdPtr = pollFds;
  int timeout = args.udp_timeout;
  while(session.GetState() != Session::end) {
    timeout = !transmission.IsSending() && !transmission.IsWaitingReply() && cmds.Available() ? 0 : args.udp_timeout;
    pollResult = poll(pollFdPtr, pollSize, timeout);
    if(wasSigint) {
      session.HandleSigint(transmission);
    } else if(pollResult == -1){
      close(sockfd);
      io::exitInternalError("poll function failed.");
    } else if(pollResult == 0) { // timeout occurred
      session.HandleSessionTimeout(cmds, transmission);
    } else { // some of the file descriptors is ready to be read
      if (pollFds[0].revents & POLLIN) { // read commands
        if (pollFds[0].revents & POLLHUP) { // read all commands redirected from file to stdin
          io::readRedirectedFileToStdin(cmds);
          io::printDbg("Reads from file.");
          pollFds[0].revents = 0;
          ++pollFdPtr;
          --pollSize;
        } else { // commands from real user
          io::printDbg("Reads from user.");
          io::readLineFromStdin(cmds, pollFds[0].events);
        }
        // test if some packet is not already being sent
        if(!transmission.IsSending() && !transmission.IsWaitingReply()) {
          cmds.NextCommand();
          session.HandleCommand(cmds, transmission);
        }
      }
      if (pollFds[1].revents & POLLIN) { // receive packet
        auto sessionState = session.GetState();
        if(sessionState == Session::start || sessionState == Session::auth){
          session.HandleSessionStartOrAuth(cmds, transmission);
        } else if(sessionState == Session::open){
          session.HandleSessionAuthorized(cmds, transmission);
        } else if(sessionState == Session::error){ // just cares only for one specific CONFIRM no more errors returned if some occur
          session.HandleSessionError(transmission);
        } else if(sessionState == Session::bye){ // just cares only for one specific CONFIRM no more errors returned if some occur
          session.HandleSessionBye(transmission);
        }
      }
    }
  }
}

void TCP_Client_loop(int sockfd){
  TCP_Session session;
  TCP_Packet sentPacket;
  TCP_Transmission transmission(sockfd);
  Command cmds;
  int pollResult;
  int pollSize = NUM_OF_FILE_DESCRIPTORS;
  pollfd pollFDs[NUM_OF_FILE_DESCRIPTORS] = {{.fd = STDIN_FILENO, .events = POLLIN},
                                             {.fd = sockfd, .events = POLLIN | POLLRDHUP}};
  pollfd* pollFdPtr = pollFDs;
  int timeout;
  while((session.GetState()) != Session::end){
    timeout = !transmission.IsWaitingReply() && cmds.Available() ? 0 : -1;
    pollResult = poll(pollFDs, pollSize, timeout);
    if(wasSigint){
      session.HandleSigint(sentPacket, transmission);
    } else if(pollResult == -1){
      close(sockfd);
      io::exitInternalError("poll failed.");
    } else if(pollResult == 0){
      cmds.NextCommand();
      session.HandleCommand(cmds, sentPacket, transmission);
    } else {
      if(pollFDs[0].revents & POLLIN){
        if(pollFDs[0].revents & POLLHUP){ // read input from file (pipe)
          io::readRedirectedFileToStdin(cmds);
          io::printDbg("Reads from file.");
          pollFDs[0].revents = 0;
          --pollSize;
          ++pollFdPtr;
        } else { // read input from user
          io::printDbg("Reads from user.");
          io::readLineFromStdin(cmds, pollFDs[0].events);
        }
        if(!transmission.IsWaitingReply()){
          cmds.NextCommand();
          session.HandleCommand(cmds, sentPacket, transmission);
        }
      }
      if(pollFDs[1].revents & POLLIN){ // received bytes from server
        transmission.ReceivePacket(); // receive bytes from server
        if(session.GetState() == Session::start || session.GetState() == Session::auth){
          session.HandleStartOrAuth(sentPacket, transmission);
        }
        if(session.GetState() == Session::open) {
          session.HandleAuthorized(sentPacket, transmission);
        }
      }
      if(pollFDs[1].revents & POLLRDHUP){
        io::printInternalError("Server closed connection.");
        shutdown(transmission.GetSockFd(), SHUT_RDWR);
        session.SetState(Session::end);
      }
    }
  }
}

void UDP_DemoServer_loop(Args args, int welcome_sock) {
  setSocketTimeout(args, welcome_sock);
  UDP_Transmission transmission(args, welcome_sock);
  UDP_DemoServer_Session session;
  Command_Test cmds;
  int pollResult;
  std::vector<pollfd> pollFDs;
  pollFDs.push_back({.fd = STDIN_FILENO, .events = POLLIN});
  pollFDs.push_back({.fd = welcome_sock, .events = POLLIN});
  int timeout = args.udp_timeout;
  while(session.GetState() != Session::end) {
    timeout = !transmission.IsSending() && !transmission.IsWaitingReply() && cmds.Available() ? 0 : args.udp_timeout;
    pollResult = poll(pollFDs.data(), pollFDs.size(), timeout);
    if(wasSigint) {
      session.HandleSigint(transmission);
    } else if(pollResult == -1){
      close(welcome_sock);
      io::exitInternalError("poll function failed.");
    } else if(pollResult == 0) { // timeout occurred
      session.HandleSessionTimeout(cmds, transmission);
    }
    // some of the file descriptors is ready to be read
    for(int index = 0; index < pollFDs.size() && pollResult > 0; index++) {
      if(!(pollFDs.at(index).revents & POLLIN)) {
        continue;
      }
      pollResult--;
      if (pollFDs.at(index).fd == STDIN_FILENO) { // read commands
        if (pollFDs.at(index).revents & POLLHUP) { // read all commands redirected from file to stdin
          io::readRedirectedFileToStdin(cmds);
          io::printDbg("Reads from file.");
          pollFDs.at(index) = pollFDs.back();
          pollFDs.pop_back();
          index--; // todo potential bug
        } else { // commands from real user
          io::printDbg("Reads from user.");
          io::readLineFromStdin(cmds, pollFDs.at(index).events);
        }
        // test if some packet is not already being sent
        if (!transmission.IsSending() && !transmission.IsWaitingReply()) {
          cmds.NextCommand();
          session.HandleCommand(cmds, transmission);
        }
      } else if (pollFDs.at(index).fd == welcome_sock) { // receive new connection packet
        auto sessionState = session.GetState();
        if (sessionState == Session::start || sessionState == Session::auth) {
          session.HandleSessionStartOrAuth(cmds, transmission);
        } else if (sessionState == Session::open) {
          session.HandleSessionAuthorized(cmds, transmission);
        } else if (sessionState ==
                   Session::error) { // just cares only for one specific CONFIRM no more errors returned if some occur
          session.HandleSessionError(transmission);
        } else if (sessionState ==
                   Session::bye) { // just cares only for one specific CONFIRM no more errors returned if some occur
          session.HandleSessionBye(transmission);
        }
      } else {

      }

    }

  }
}

void TCP_DemoServer_loop(int sockfd) {

}