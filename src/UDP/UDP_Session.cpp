/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 8. 3. 2024                 *
 * * * * * * * * * * * * * * * * * * * */

#include <iostream>
#include <chrono>
#include <queue>
#include <poll.h>
#include <sstream>
#include "../../include/Packet.h"
#include "../../include/UDP/UDP_Session.h"
#include "../../include/arg_parse.h"
#include "../../include/Command.h"
#include "../../include/UDP/UDP_Transmission.h"
#include "../../include/IO.h"

using namespace std;

const int NUM_OF_FILE_DESCRIPTORS = 2;

// private

void UDP_Session::HandleCommand(const string & strCmd, UDP_Transmission &transmission) {
  Command cmd;
  cmd.ReadCommand(strCmd);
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
    transmission.SendPacketWithTries();
  } else if(cmdType == Command::C_JOIN){
    if (state != authorized){
      io::printInternalError("You are not authorized for changing channels. Use command /help.");
      return;
    }
    Command::JOIN joinArgs = cmd.GetJoinArgs();
    unique_ptr<UDP_Packet> joinPacket = CreateJoinPacket(joinArgs.channelId);
    transmission.SetPacketToBeSend(std::move(joinPacket));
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
}

void UDP_Session::HandleSessionStart(Command cmd, UDP_Transmission & transmission){
  Command::AUTH auth_args = cmd.GetAuthArgs();
  auto auth = CreateAuthPacket(auth_args.username, auth_args.displayName, auth_args.secret);
  // send packet auth
  int tries = transmission.GetUdpRetransmissions(); // needs to be inside of transmission
  while(tries >= 0 && state == State::start) {
    transmission.SendPacket(auth->GetBuffer());
    tries--;
    for (int order = 0; order < 2; order++) {
      if(!transmission.ReceivePacket()) {
        break;
      }
      try {
        // checking received packets
        auto packet = ReadIncomingPacket(transmission.GetReceivedBuffer());
        Packet::Type packetType = packet->GetPacketType();
        if (packetType != Packet::Type::CONFIRM) {
          if(lastReceivedMsgID < packet->GetMsgId()){
            SetLastReceivedMsgID(packet->GetMsgId());
          }
          auto confPacket = CreateConfirmPacket(packet->GetMsgId());
          transmission.SendPacket(confPacket->GetBuffer());
        }
        if (packetType == Packet::Type::CONFIRM) {
          if(!transmission.CheckDefaultServerSrcPort()){
            errorMsg = "Packet CONFIRM did not come from default server port.";
            state = error;
            continue;
          }
          if (packet->GetMsgId() != auth->GetMsgId()) {
            errorMsg = "Packet CONFIRM had different refMsgId.";
            state = error;
          }
        } else if (packetType == Packet::Type::REPLY) {
          auto replyPacket = dynamic_cast<UDP_REPLY_Packet *>(packet.get());
          if(replyPacket->GetRefMsgId() != auth->GetMsgId()){
            errorMsg = "REPLY packet not referencing AUTH packet.";
            state = error;
          }
          if (replyPacket->GetResult() && (state != error)) {
            state = authorized;
          }
          continue;
        } else if (packetType == Packet::Type::ERR) {
          state = bye;
          return;
        } else {
          errorMsg = "Got packet " + Packet::type_str.at(packetType) + ", expected REPLY, CONFIRM or ERR packet.";
          state = error;
        }
      } catch (const std::logic_error &e) {
        io::dbgError(e.what());
        continue;
      }
    }
  }
  // no Packets were caught
  if(state == start){
    io::printInternalError("No packet from server was received.");
    state = bye;
  }
}

void UDP_Session::HandleSessionAuthorized(Command cmd, UDP_Transmission & transmission) {

}

void UDP_Session::HandleSessionError(UDP_Transmission & transmission) {

}

void UDP_Session::HandleSessionBye(UDP_Transmission &transmission) {
  auto byePacket = CreateByePacket();
  int tries = transmission.GetUdpRetransmissions();
  bool confirmed = false;

  while(tries >= 0 && !confirmed){
    transmission.SendPacket(byePacket->GetBuffer());
    tries--;
    while(true) { // loop for catching more packets than were requested and could cause to over sending the bye message
      if (!transmission.ReceivePacketCheckSrcPort()) {
        break;
      }
      try {
        auto packet = ReadIncomingPacket(transmission.GetReceivedBuffer());
        Packet::Type packetType = packet->GetPacketType();
        if (packetType == Packet::Type::CONFIRM) {
          if(packet->GetMsgId() == byePacket->GetMsgId()) {
            confirmed = true;
            break;
          }
        }
      } catch (const std::logic_error &e) {
        io::dbgError(e.what());
        continue;
      }
    }
  }
  state = end;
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
  auto auth_packet = make_unique<UDP_AUTH_Packet>(msgId, username, display_name, secret);
  auth_packet->WritePacketContent();
  displayName = display_name;
  msgId++;
  return auth_packet;
}

unique_ptr<UDP_JOIN_Packet> UDP_Session::CreateJoinPacket(const std::string &channelID) {
  auto join_packet = make_unique<UDP_JOIN_Packet>(msgId, channelID, displayName);
  join_packet->WritePacketContent();
  msgId++;
  return join_packet;
}

unique_ptr<UDP_MSG_Packet> UDP_Session::CreateMsgPacket(const std::string &msg) {
  auto msg_packet = make_unique<UDP_MSG_Packet>(msgId, displayName, msg);
  msg_packet->WritePacketContent();
  msgId++;
  return msg_packet;
}

unique_ptr<UDP_ERR_Packet> UDP_Session::CreateErrPacket(const std::string &errmsg) {
  auto err_packet = make_unique<UDP_ERR_Packet>(msgId, displayName, errmsg);
  err_packet->WritePacketContent();
  msgId++;
  return err_packet;
}

unique_ptr<UDP_BYE_Packet> UDP_Session::CreateByePacket() {
  auto bye_packet = make_unique<UDP_BYE_Packet>(msgId);
  bye_packet->WritePacketContent();
  msgId++;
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
  queue<string> commands;
  int pollResult;
  pollfd pollFds[NUM_OF_FILE_DESCRIPTORS] = {{.fd = STDIN_FILENO, .events = POLLIN},
                                             {.fd = sockfd, .events = POLLIN}};
  while((sessionState = session.GetState()) != end) {
    pollResult = poll(pollFds, NUM_OF_FILE_DESCRIPTORS, args.udp_timeout);
    if(pollResult == -1){
      close(sockfd);
      io::exitInternalError("poll function failed.");
    } else if(pollResult == 0) { // timeout occurred
      if(transmission.IsSending()) {
        if(transmission.IsGood()){
          transmission.SendPacketWithTries();
        } else if(sessionState == start){
          session.state = bye;
          io::printInternalError("Server is not responding.");
          auto byePacket = session.CreateByePacket();
          transmission.SetPacketToBeSend(std::move(byePacket));
          transmission.SendPacketWithTries();
        } else if(sessionState == authorized){

        } else if(sessionState == State::error){

        } else if(sessionState == bye){
          transmission.ClearPacketToBeSent();
          session.state = end;
        } else if(sessionState == end){

        }
      } else if(!commands.empty()){
        session.HandleCommand(commands.front(), transmission);
        commands.pop();
      }
      continue;
    } else { // some of the file descriptors is ready to be read
      if (pollFds[0].revents & POLLIN) { // read commands
        if (pollFds[0].revents & POLLHUP) { // read all commands redirected from file to stdin
          io::readRedirectedFileToStdin(commands);
        } else { // commands from real user
          io::readLineFromStdin(commands);
        }
        // test if some packet is not already being sent
        if(!transmission.IsSending()) {
          session.HandleCommand(commands.front(), transmission);
          commands.pop();
        }
      }
      if (pollFds[1].revents & POLLIN) { // receive packet

      }
    }


    // states which needs input from user
    if(sessionState == start){
      //session.HandleSessionStart(cmd, transmission);
    } else if(sessionState == authorized){
      //session.HandleSessionAuthorized(cmd, transmission);
    }
    sessionState = session.GetState();
    // states of Session which does not needs any commands from user
    if(sessionState == error){
      session.HandleSessionError(transmission);
    } else if (sessionState == bye){
      session.HandleSessionBye(transmission);
    }
  }
}

void UDP_Session::PrintReceivedPacket(const vector<unsigned char> & buff) {
  unique_ptr<UDP_Packet> receive_packet;
  try {
    receive_packet = ReadIncomingPacket(buff);
  } catch (const std::logic_error & e){
    io::dbgError("Incoming Packet, " + string(e.what()));
  }
  if(auto replyPacket = dynamic_cast<UDP_REPLY_Packet*>(receive_packet.get())){
    replyPacket->PrintPacket();
  } else if(auto msgPacket = dynamic_cast<UDP_MSG_Packet*>(receive_packet.get())){
    msgPacket->PrintPacket();
  } else if(auto errPacket = dynamic_cast<UDP_ERR_Packet*>(receive_packet.get())){
    errPacket->PrintPacket();
  }
}