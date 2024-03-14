/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 8. 3. 2024                 *
 * * * * * * * * * * * * * * * * * * * */

#include <iostream>
#include "../../include/Packet.h"
#include "../../include/UDP/UDP_Session.h"
#include "../../include/arg_parse.h"
#include "../../include/Command.h"
#include "../../include/UDP/UDP_Transmission.h"
#include "../../include/Output.h"

using namespace std;

// private

void UDP_Session::HandleSessionStart(Command cmd, UDP_Transmission & transmission){
  Command::AUTH auth_args = cmd.GetAuthArgs();
  auto auth = CreateAuthPacket(auth_args.username, auth_args.displayName, auth_args.secret);
  // send packet auth
  int tries = transmission.GetUdpRetransmissions(); // needs to be inside of transmission
  while(tries < 0 && state == State::start) {
    transmission.SendPacket(auth->GetBuffer());
    tries--;
    for (int order = 0; order < 2; order++) {
      if (order == 0 && !transmission.ReceivePacket()) {
        break;
      } else if (order == 1 && !transmission.ReceivePacketCheckSrcPort()){
        break;
      }
      try {
        // checking received packets
        auto packet = ReadIncomingPacket(transmission.GetBuffer());
        if (packet->GetPacketType() != Packet::Type::CONFIRM) {
          if(lastReceivedMsgID < packet->GetMsgId()){ // TODO maybe i should even handle cases when the number is bigger two times or let it be like it will suit the server
            SetLastReceivedMsgID(packet->GetMsgId());
          }
          auto confPacket = CreateConfirmPacket(packet->GetMsgId());
          transmission.SendPacket(confPacket->GetBuffer());
        }
        if (auto confirmPacket = dynamic_cast<UDP_CONFIRM_Packet *>(packet.get())) {
          if (confirmPacket->GetMsgId() != auth->GetMsgId()) {
            auto errorPacket = CreateErrPacket("Packet CONFIRM has different refMsgId.");
            transmission.SendPacket(errorPacket->GetBuffer());
          }
//          if (!transmission.ReceivePacketCheckSrcPort()) {
//            continue;
//          }
//          packet = ReadIncomingPacket(transmission.GetBuffer());
//          if (auto replyPacket = dynamic_cast<UDP_REPLY_Packet *>(packet.get())) {
//            auto confPacket = CreateConfirmPacket(replyPacket->GetMsgId());
//            transmission.SendPacket(confPacket->GetBuffer()); // TODO verify that the reply is for the right auth packet
//            SetLastReceivedMsgID(replyPacket->GetMsgId());
//            if (replyPacket->GetResult()) {
//              state = State::authorized;
//            }
//            break;
//          }
        } else if (auto replyPacket = dynamic_cast<UDP_REPLY_Packet *>(packet.get())) {
//          auto confPacket = CreateConfirmPacket(replyPacket->GetMsgId());
//          transmission.SendPacket(confPacket->GetBuffer()); // TODO verify that the reply is for the right auth packet
//          SetLastReceivedMsgID(replyPacket->GetMsgId());
          if (replyPacket->GetResult()) {
            state = State::authorized;
          }
          continue;
        } else if (auto errPacket = dynamic_cast<UDP_ERR_Packet *>(packet.get())) {
          auto confPacket = CreateConfirmPacket(errPacket->GetMsgId());
          transmission.SendPacket(confPacket->GetBuffer());

        }

      } catch (const std::logic_error &e) {
        output::dbgError(e.what());
        continue;
      }
    }
  }
  // receive packet confirmation and reply can be positive and negative
}

void UDP_Session::HandleSessionAuthorized(Command cmd, UDP_Transmission & transmission) {

}

void UDP_Session::HandleSessionError(Command cmd, UDP_Transmission & transmission) {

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
  Command cmd;
  while(true) {
    cmd = WaitForCommand(session.GetState());
    if(cmd.GetType() == Command::C_RENAME) { // Handle rename command
      auto renameArgs = cmd.GetRenameArgs();
      session.displayName = renameArgs.displayName;
      continue;
    }
    switch (session.GetState()) {
      case start:
        session.HandleSessionStart(cmd, transmission);
        break;
      case authorized:
        session.HandleSessionAuthorized(cmd, transmission);
        break;
      case error:
        session.HandleSessionError(cmd, transmission);
        break;
    }
  }
}

void UDP_Session::PrintReceivedPacket(const vector<unsigned char> & buff) {
  unique_ptr<UDP_Packet> receive_packet;
  try {
    receive_packet = ReadIncomingPacket(buff);
  } catch (const std::logic_error & e){
    output::dbgError("Incoming Packet, " + string(e.what()));
  }
  if(auto replyPacket = dynamic_cast<UDP_REPLY_Packet*>(receive_packet.get())){
    replyPacket->PrintPacket();
  } else if(auto msgPacket = dynamic_cast<UDP_MSG_Packet*>(receive_packet.get())){
    msgPacket->PrintPacket();
  } else if(auto errPacket = dynamic_cast<UDP_ERR_Packet*>(receive_packet.get())){
    errPacket->PrintPacket();
  }
}