/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 8. 3. 2024                 *
 * * * * * * * * * * * * * * * * * * * */

#include <queue>
#include <poll.h>
#include <sstream>
#include "../../include/Packet.h"
#include "../../include/UDP/UDP_Session.h"
#include "../../include/Command.h"
#include "../../include/IO.h"

using namespace std;

const int NUM_OF_FILE_DESCRIPTORS = 2;

void UDP_Session::HandleCommand(Command & cmd, UDP_Transmission &transmission) {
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
    unique_ptr<UDP_Packet> authPacket = CreateAuthPacket(authArgs.username, authArgs.displayName, authArgs.secret);
    transmission.SetPacketToBeSend(std::move(authPacket));
    transmission.SetWaitingForReply();
    transmission.SendPacketWithTries();
  } else if(cmdType == Command::C_JOIN){
    if (state != authorized){
      io::printInternalError("You are not authorized for changing channels. Use command /help.");
      return;
    }
    Command::JOIN joinArgs = cmd.GetJoinArgs();
    unique_ptr<UDP_Packet> joinPacket = CreateJoinPacket(joinArgs.channelId);
    transmission.SetPacketToBeSend(std::move(joinPacket));
    transmission.SetWaitingForReply();
    transmission.SendPacketWithTries();
  }
  else if (cmdType == Command::C_MSG) {
    if (state != authorized) {
      io::printInternalError("To be able to send messages first authorize with use of /auth, for more type /help");
      return;
    }
    Command::MSG msgArgs = cmd.GetMsgArgs();
    unique_ptr<UDP_Packet> msgPacket = CreateMsgPacket(msgArgs.msg);
    transmission.SetPacketToBeSend(std::move(msgPacket));
    transmission.SendPacketWithTries();
  }
  else if (cmdType == Command::C_BYE) {
    if(state != authorized) {
      state = end;
    } else {
      SendByePacket(transmission);
    }
  }
}

void UDP_Session::HandleSessionStart(Command & cmd, UDP_Transmission & transmission){
  if(!transmission.ReceivePacket()) {
    return;
  }
  try {
    // checking received packets
    auto packet = ReadIncomingPacket(transmission.GetReceivedBuffer());
    Packet::Type packetType = packet->GetPacketType();
    if(packet->AnyError()){
      io::printInternalError(packet->StrError());
    }
    if(UDP_Packet::Errors::E_MISSING_MSG_ID & packet->GetErrors()){
      state = end;
      return;
    }
    if (packetType != Packet::Type::CONFIRM) {
      if(receivedMsgIDs.find(packet->GetMsgId()) == receivedMsgIDs.end()){
        SetLastReceivedMsgID(packet->GetMsgId());
        UDP_Session::PrintReceivedPacket(packet.get());
      }
      auto confPacket = CreateConfirmPacket(packet->GetMsgId());
      transmission.SendPacket(confPacket.get());
    }
    if(packet->AnyError()){
      state = end;
      return;
    }
    if (packetType == Packet::Type::CONFIRM){
      if(!transmission.CheckDefaultServerSrcPort()){
        io::printInternalError("Packet CONFIRM did not come from default server port.");
        SendByePacket(transmission);
        return;
      }
      if (packet->GetMsgId() != transmission.GetSentPacketMsgID()) {
        io::printInternalError("Packet CONFIRM had different refMsgId.");
        SendByePacket(transmission);
        return;
      } else {
        transmission.ClearPacketToBeSent();
      }
    } else if (packetType == Packet::Type::REPLY) {
      auto replyPacket = dynamic_cast<UDP_REPLY_Packet *>(packet.get());
      if(replyPacket->GetRefMsgId() > transmission.GetSentPacketMsgID()){
        string errMsg = "REPLY packet not referencing AUTH packet.";
        io::printInternalError(errMsg);
        SendErrorPacket(errMsg, transmission);
        return;
      } else if(replyPacket->GetRefMsgId() == transmission.GetSentPacketMsgID()) {
        if (replyPacket->GetResult()) { // positive Reply
          state = authorized;
        } else {
          transmission.CheckSrcPort(); // !REPLY setting default port back to sockaddr_in struct
        }
        transmission.ClearWaitingForReply();
        if (cmd.NextCommand()) {
          HandleCommand(cmd, transmission);
        }
      }
    } else if (packetType == Packet::Type::ERR) {
      SendByePacket(transmission);
    } else { // received unexpected packet
      string errMsg = "Got packet " + Packet::type_str.at(packetType) + ", expected REPLY, CONFIRM or ERR packet.";
      io::printInternalError(errMsg);
      SendErrorPacket(errMsg, transmission);
    }
  } catch (const std::logic_error &e) { // UNKNOWN Packet
    io::printDbg(e.what());
    io::printInternalError("Unknown packet was received.");
    SendByePacket(transmission);
  }
}

void UDP_Session::HandleSessionAuthorized(Command & cmd, UDP_Transmission & transmission) {
  if(!transmission.ReceivePacketCheckSrcPort()) {
    return;
  }
  try {
    // checking received packets
    auto packet = ReadIncomingPacket(transmission.GetReceivedBuffer());
    Packet::Type packetType = packet->GetPacketType();
    if (packet->AnyError()) {
      io::printInternalError(packet->StrError());
    }
    if (UDP_Packet::Errors::E_MISSING_MSG_ID & packet->GetErrors()) {
      SendErrorPacket(packet->StrError(), transmission);
      return;
    }
    if (packetType != Packet::Type::CONFIRM) {
      if (receivedMsgIDs.find(packet->GetMsgId()) == receivedMsgIDs.end()) {
        SetLastReceivedMsgID(packet->GetMsgId());
        UDP_Session::PrintReceivedPacket(packet.get());
      }
      auto confPacket = CreateConfirmPacket(packet->GetMsgId());
      transmission.SendPacket(confPacket.get());
    }
    if (packet->AnyError()) {
      SendErrorPacket(packet->StrError(), transmission);
      return;
    }
    if (packetType == Packet::Type::CONFIRM) { // CONFIRM packet received
      if (packet->GetMsgId() > msgId) { // refMsgId not corresponding to any sent packet
        string errMsg = "Received CONFIRM packet not referencing any sent packet.";
        io::printInternalError(errMsg);
        SendErrorPacket(errMsg, transmission);
        return;
      } else if (packet->GetMsgId() == transmission.GetSentPacketMsgID()) {
        transmission.ClearPacketToBeSent();
        if (!transmission.IsWaitingReply() && cmd.NextCommand()) {
          HandleCommand(cmd, transmission);
        }
      }
    } else if (packetType == Packet::Type::REPLY) {
      auto replyPacket = dynamic_cast<UDP_REPLY_Packet *>(packet.get());
      if (replyPacket->GetRefMsgId() > transmission.GetSentPacketMsgID()) {
        string errMsg = "REPLY packet not referencing JOIN packet.";
        io::printInternalError(errMsg);
        SendErrorPacket(errMsg, transmission);
        return;
      } else if (replyPacket->GetRefMsgId() == transmission.GetSentPacketMsgID()) {
        transmission.ClearWaitingForReply();
        if (!transmission.IsSending() && cmd.NextCommand()) {
          HandleCommand(cmd, transmission);
        }
      }
    } else if(packetType == Packet::Type::MSG) {
      if(!transmission.IsSending() && !transmission.IsWaitingReply() && cmd.NextCommand()){
        HandleCommand(cmd, transmission);
      }
    } else if (packetType == Packet::Type::ERR) {
      SendByePacket(transmission);
    } else if(packetType == Packet::Type::BYE) {
      state = end;
    } else { // received unexpected packet
      string errMsg = "Got packet " + Packet::type_str.at(packetType) + ", expected REPLY, CONFIRM or ERR packet.";
      io::printInternalError(errMsg);
      SendErrorPacket(errMsg, transmission);
    }
  } catch (const std::logic_error &e) { // UNKNOWN Packet
    io::printDbg(e.what());
    string errMsg = "Unknown packet was received.";
    io::printInternalError(errMsg);
    SendErrorPacket(errMsg, transmission);
  }
}

void UDP_Session::HandleSessionError(UDP_Transmission & transmission) {
  if(!transmission.ReceivePacketCheckSrcPort()) {
    return;
  }
  try {
    // checking received packets
    auto packet = ReadIncomingPacket(transmission.GetReceivedBuffer());
    Packet::Type packetType = packet->GetPacketType();
    if(UDP_Packet::Errors::E_MISSING_MSG_ID & packet->GetErrors()){
      return;
    }
    if (packetType != Packet::Type::CONFIRM) {
      if(receivedMsgIDs.find(packet->GetMsgId()) == receivedMsgIDs.end()){
        SetLastReceivedMsgID(packet->GetMsgId());
        UDP_Session::PrintReceivedPacket(packet.get());
      }
      auto confPacket = CreateConfirmPacket(packet->GetMsgId());
      transmission.SendPacket(confPacket.get());
    } else { // CONFIRM packet received
      if(packet->GetMsgId() > msgId){ // refMsgId not corresponding to any sent packet
        return;
      }
      else if (packet->GetMsgId() == transmission.GetSentPacketMsgID()) {
        SendByePacket(transmission);
      }
    }
  } catch (const std::logic_error &e) { // UNKNOWN Packet
    io::printDbg(e.what());
  }
}

void UDP_Session::HandleSessionBye(UDP_Transmission &transmission) {
  if(!transmission.ReceivePacketCheckSrcPort()) {
    return;
  }
  try {
    // checking received packets
    auto packet = ReadIncomingPacket(transmission.GetReceivedBuffer());
    Packet::Type packetType = packet->GetPacketType();
    if(UDP_Packet::Errors::E_MISSING_MSG_ID & packet->GetErrors()){
      return;
    }
    if (packetType != Packet::Type::CONFIRM) {
      if(receivedMsgIDs.find(packet->GetMsgId()) == receivedMsgIDs.end()){
        SetLastReceivedMsgID(packet->GetMsgId());
        UDP_Session::PrintReceivedPacket(packet.get());
      }
      auto confPacket = CreateConfirmPacket(packet->GetMsgId());
      transmission.SendPacket(confPacket.get());
    } else { // CONFIRM packet received
      if(packet->GetMsgId() > msgId){ // refMsgId not corresponding to any sent packet
        return;
      }
      else if (packet->GetMsgId() == transmission.GetSentPacketMsgID()) {
        state = end;
      }
    }
  } catch (const std::logic_error &e) { // UNKNOWN Packet
    io::printDbg(e.what());
  }
}

void UDP_Session::HandleSessionTimeout(Command & commands, UDP_Transmission &transmission) {
  if(transmission.IsSending()) {
    if(transmission.IsGood()){
      transmission.SendPacketWithTries();
    } else{
      io::printInternalError("Server is not responding.");
      transmission.ClearPacketToBeSent();
      state = end;
    }
  } else if(transmission.IsWaitingReply()) {
    if (transmission.IsGood()) {
      transmission.DecreseTries();
    } else {
      transmission.ClearWaitingForReply();
      SendByePacket(transmission);
    }
  } else if(commands.NextCommand()){
    HandleCommand(commands, transmission);
  }
}

void UDP_Session::SendByePacket(UDP_Transmission &transmission) {
  state = bye;
  auto byePacket = CreateByePacket();
  transmission.ClearWaitingForReply();
  transmission.SetPacketToBeSend(std::move(byePacket));
  transmission.SendPacketWithTries();
}

void UDP_Session::SendErrorPacket(const std::string &errMsg, UDP_Transmission &transmission) {
  state = error;
  auto errorPacket = CreateErrPacket(errMsg);
  transmission.ClearWaitingForReply();
  transmission.SetPacketToBeSend(std::move(errorPacket));
  transmission.SendPacketWithTries();
}

unique_ptr<UDP_ERR_Packet> UDP_Session::CreateErrPacket() {
  auto err_packet = make_unique<UDP_ERR_Packet>(msgId, displayName, errorMsg);
  err_packet->WritePacketContent();
  msgId++;
  return err_packet;
}

// public

UDP_Session::UDP_Session()= default;

unique_ptr<UDP_AUTH_Packet> UDP_Session::CreateAuthPacket(const std::string &username, const string & display_name, const std::string &secret) {
  msgId++;
  auto auth_packet = make_unique<UDP_AUTH_Packet>(msgId, username, display_name, secret);
  auth_packet->WritePacketContent();
  displayName = display_name;
  return auth_packet;
}

unique_ptr<UDP_JOIN_Packet> UDP_Session::CreateJoinPacket(const std::string &channelID) {
  msgId++;
  auto join_packet = make_unique<UDP_JOIN_Packet>(msgId, channelID, displayName);
  join_packet->WritePacketContent();
  return join_packet;
}

unique_ptr<UDP_MSG_Packet> UDP_Session::CreateMsgPacket(const std::string &msg) {
  msgId++;
  auto msg_packet = make_unique<UDP_MSG_Packet>(msgId, displayName, msg);
  msg_packet->WritePacketContent();
  return msg_packet;
}

unique_ptr<UDP_ERR_Packet> UDP_Session::CreateErrPacket(const std::string &errmsg) {
  msgId++;
  auto err_packet = make_unique<UDP_ERR_Packet>(msgId, displayName, errmsg);
  err_packet->WritePacketContent();
  return err_packet;
}

unique_ptr<UDP_BYE_Packet> UDP_Session::CreateByePacket() {
  msgId++;
  auto bye_packet = make_unique<UDP_BYE_Packet>(msgId);
  bye_packet->WritePacketContent();
  return bye_packet;
}

unique_ptr<UDP_CONFIRM_Packet> UDP_Session::CreateConfirmPacket(uint16_t refMsgId) {
  auto confirmPacket = make_unique<UDP_CONFIRM_Packet>(refMsgId);
  confirmPacket->WritePacketContent();
  return confirmPacket;
}

void UDP_Session::ChangeDisplayName(const std::string &display_name) {
  displayName = display_name;
}

void UDP_Session::ChangeState(UDP_Session::State next_state) {
  state = next_state;
}

unique_ptr<UDP_Packet> UDP_Session::ReadIncomingPacket(const vector<unsigned char> & buffer) {
  Packet::Type packet_type = UDP_Packet::GetPacketType(buffer);
  unique_ptr<UDP_Packet> any_packet;
  switch (packet_type){
    case Packet::Type::JOIN:
      any_packet = std::make_unique<UDP_JOIN_Packet>(buffer);
      break;
    case Packet::Type::AUTH:
      any_packet = std::make_unique<UDP_AUTH_Packet>(buffer);
      break;
    case Packet::Type::MSG:
      any_packet = std::make_unique<UDP_MSG_Packet>(buffer);
      break;
    case Packet::Type::REPLY:
      any_packet = std::make_unique<UDP_REPLY_Packet>(buffer);
      break;
    case Packet::Type::ERR:
      any_packet = std::make_unique<UDP_ERR_Packet>(buffer);
      break;
    case Packet::Type::CONFIRM:
      any_packet = std::make_unique<UDP_CONFIRM_Packet>(buffer);
      break;
    case Packet::Type::BYE:
      any_packet = std::make_unique<UDP_BYE_Packet>(buffer);
      break;
    default:
      throw std::logic_error("Unknown packet format or type.");
  }
  any_packet->ReadPacketContent();
  return any_packet;
}

void UDP_Session::Start(ArgsClient args, int sockfd) {
  setSocketTimeout(args, sockfd);
  UDP_Transmission transmission(args, sockfd);
  UDP_Session session;
  UDP_Session::State sessionState;
  Command cmds;
  int pollResult;
  int pollSize = NUM_OF_FILE_DESCRIPTORS;
  pollfd pollFds[NUM_OF_FILE_DESCRIPTORS] = {{.fd = STDIN_FILENO, .events = POLLIN},
                                             {.fd = sockfd, .events = POLLIN}};
  pollfd* pollFdPtr = pollFds;
  while((sessionState = session.GetState()) != end) {
    pollResult = poll(pollFdPtr, pollSize, args.udp_timeout);
    if(wasSigint) {
      if (session.state == authorized) {
        session.SendByePacket(transmission);
      } else {
        session.state = end;
      }
      wasSigint = false;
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
        if(sessionState == start){
          session.HandleSessionStart(cmds, transmission);
        } else if(sessionState == authorized){
          session.HandleSessionAuthorized(cmds, transmission);
        } else if(sessionState == error){ // just cares only for one specific CONFIRM no more errors returned if some occur
          session.HandleSessionError(transmission);
        } else if(sessionState == bye){ // just cares only for one specific CONFIRM no more errors returned if some occur
          session.HandleSessionBye(transmission);
        }
      }
    }
  }
}

void UDP_Session::PrintReceivedPacket(UDP_Packet* receivedPacket) {
  if(auto replyPacket = dynamic_cast<UDP_REPLY_Packet*>(receivedPacket)){
    replyPacket->PrintPacket();
  } else if(auto msgPacket = dynamic_cast<UDP_MSG_Packet*>(receivedPacket)){
    msgPacket->PrintPacket();
  } else if(auto errPacket = dynamic_cast<UDP_ERR_Packet*>(receivedPacket)){
    errPacket->PrintPacket();
  } else if(io::debug){
    receivedPacket->PrintPacket();
  }
}