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

// private

void TCP_Session::HandleCommand(Command & cmd, TCP_Transmission &transmission, TCP_Packet & sentPacket) {
  Command::Type cmdType = cmd.GetType();
  if (cmdType == Command::C_HELP) {
    Command::PrintCommandHelp();
  } else if (cmdType == Command::C_UNKNOWN) {
    io::printInternalError("Type '/help' for supported Commands.");
  } else if (cmdType == Command::C_RENAME) { // Handle rename command
    auto renameArgs = cmd.GetRenameArgs();
    displayName = renameArgs.displayName;
  } else if (cmdType == Command::C_AUTH) {
    if (state != start) {
      io::printInternalError("Already authorized try another command or message with use of /help.");
      return;
    }
    Command::AUTH authArgs = cmd.GetAuthArgs();
    sentPacket.SetAuthPacket(authArgs.username, authArgs.displayName, authArgs.secret);
    sentPacket.WritePacketContent();
    displayName = authArgs.displayName;
    transmission.SendPacket(sentPacket);
    transmission.SetWaitingForReply();
  } else if(cmdType == Command::C_JOIN){
    if (state != authorized){
      io::printInternalError("You are not authorized for changing channels. Use command /help.");
      return;
    }
    Command::JOIN joinArgs = cmd.GetJoinArgs();
    sentPacket.SetJoinPacket(joinArgs.channelId, displayName);
    sentPacket.WritePacketContent();
    transmission.SendPacket(sentPacket);
    transmission.SetWaitingForReply();
  }
  else if (cmdType == Command::C_MSG) {
    if (state != authorized) {
      io::printInternalError("To be able to send messages first authorize with use of /auth, for more type /help");
      return;
    }
    Command::MSG msgArgs = cmd.GetMsgArgs();
    sentPacket.SetMsgPacket(displayName, msgArgs.msg);
    sentPacket.WritePacketContent();
    transmission.SendPacket(sentPacket);
  }
  else if (cmdType == Command::C_BYE) {
    if(state != authorized) {
      state = end;
      shutdown(transmission.GetSockFd(), SHUT_RDWR);
    } else {
      ProcessBye(transmission, sentPacket);
    }
  }
}

void TCP_Session::HandleStart(TCP_Transmission &transmission, TCP_Packet &sentPacket) {
  TCP_Packet recvPacket;
  try {
    while (transmission.IsPendingMessage() && state == start) {
      string pendingMsg = transmission.GetPendingMessage();
      recvPacket.SetMsg(pendingMsg);
      recvPacket.ReadPacketContent();
      Packet::Type packetType = recvPacket.GetPacketType();
      if(recvPacket.AnyError()){
        io::printInternalError(recvPacket.StrError());
        ProcessErr(transmission, sentPacket, recvPacket.StrError());
        break;
      }
      recvPacket.PrintPacket();
      if(packetType == Packet::REPLY){
        transmission.ClearWaitingForReply();
        if(recvPacket.GetResult()){
          state = authorized;
        }
      } else if(packetType == Packet::ERR){
        ProcessBye(transmission, sentPacket);
      } else{
        string errMsg = "Unexpected message received.";
        io::printInternalError(errMsg);
        ProcessErr( transmission, sentPacket, errMsg);
      }
    }
  } catch (const std::logic_error & e){
    io::printInternalError(e.what());
    ProcessErr(transmission, sentPacket, e.what());
  }
}

void TCP_Session::HandleAuthorized(TCP_Transmission &transmission, TCP_Packet &sentPacket) {
  TCP_Packet recvPacket;
  try {
    while (transmission.IsPendingMessage() && state == authorized) {
      string pendingMsg = transmission.GetPendingMessage();
      recvPacket.SetMsg(pendingMsg);
      recvPacket.ReadPacketContent();
      Packet::Type packetType = recvPacket.GetPacketType();
      if(recvPacket.AnyError()){
        io::printInternalError(recvPacket.StrError());
        ProcessErr(transmission, sentPacket, recvPacket.StrError());
        break;
      }
      recvPacket.PrintPacket();
      if(packetType == Packet::REPLY) {
        transmission.ClearWaitingForReply();
      } else if(packetType == Packet::ERR){
        ProcessBye(transmission, sentPacket);
      } else if(packetType == Packet::BYE) {
        state = end;
        shutdown(transmission.GetSockFd(), SHUT_RDWR);
      } else if(packetType != Packet::MSG){
        string errMsg = "Got packet " + Packet::type_str.at(packetType) + "but expected MSG, REPLY, CONFIRM or ERR packet.";
        io::printInternalError(errMsg);
        ProcessErr( transmission, sentPacket, errMsg);
      }
    }
  } catch (const std::logic_error & e){
    io::printInternalError(e.what());
    ProcessErr(transmission, sentPacket, e.what());
  }
}

void TCP_Session::ProcessErr(TCP_Transmission &transmission, TCP_Packet &sentPacket, const string & errMsg) {
  SendErrPacket(sentPacket, transmission, errMsg);
  SendByePacket(sentPacket, transmission);
  state = end;
  shutdown(transmission.GetSockFd(), SHUT_RDWR);
}

void TCP_Session::ProcessBye(TCP_Transmission &transmission, TCP_Packet &sentPacket) {
  SendByePacket(sentPacket, transmission);
  state = end;
  shutdown(transmission.GetSockFd(), SHUT_RDWR);
}

void TCP_Session::SendByePacket(TCP_Packet &sentPacket, TCP_Transmission &transmission) {
  sentPacket.SetByePacket();
  sentPacket.WritePacketContent();
  transmission.SendPacket(sentPacket);
}

void TCP_Session::SendErrPacket(TCP_Packet &sentPacket, TCP_Transmission &transmission, const string & errMsg){
  sentPacket.SetErrPacket(displayName, errMsg);
  sentPacket.WritePacketContent();
  transmission.SendPacket(sentPacket);
}

// public

void TCP_Session::Start(int sockfd) {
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
  while((session.GetState()) != end){
    timeout = !transmission.IsWaitingReply() && cmds.Available() ? 0 : -1;
    pollResult = poll(pollFDs, pollSize, timeout);
    if(wasSigint){
      session.ProcessBye(transmission, sentPacket);
      continue;
    }
    if(pollResult == -1){
      close(sockfd);
      io::exitInternalError("poll failed.");
    }
    if(pollResult == 0){
      cmds.NextCommand();
      session.HandleCommand(cmds, transmission, sentPacket);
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
          session.HandleCommand(cmds, transmission, sentPacket);
        }
      }
      if(pollFDs[1].revents & POLLIN){ // received bytes from server
        transmission.ReceivePacket(); // receive bytes from server
        if(session.GetState() == start){
          session.HandleStart(transmission, sentPacket);
        }
        if(session.GetState() == authorized) {
          session.HandleAuthorized(transmission, sentPacket);
        }
      }
      if(pollFDs[1].revents & POLLRDHUP){
        io::printInternalError("Server closed connection.");
        shutdown(transmission.GetSockFd(), SHUT_RDWR);
        session.SetState(end);
      }
    }
  }
}
