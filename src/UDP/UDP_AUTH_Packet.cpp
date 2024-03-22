/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 27. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#include "../../include/UDP/UDP_AUTH_Packet.h"
#include "../../include/IO.h"

UDP_AUTH_Packet::UDP_AUTH_Packet(unsigned short msgId, const std::string &userName, const std::string &displayName,
                                 const std::string &secret) {
  msg_id = msgId;
  username = userName;
  display_name = displayName;
  this->secret = secret;
}

UDP_AUTH_Packet::UDP_AUTH_Packet(const vector<unsigned char> &new_buffer) {
  buffer = new_buffer;
}

void UDP_AUTH_Packet::WritePacketContent() {
  buffer.clear();
  AppendTypeToBuffer(Packet::Type::AUTH);
  AppendMsgIdToBuffer(msg_id);
  AppendStringToBuffer(username);
  AppendStringToBuffer(display_name);
  AppendStringToBuffer(secret);
}

Packet::Type UDP_AUTH_Packet::GetPacketType() const {
  return Packet::Type::AUTH;
}

void UDP_AUTH_Packet::ReadPacketContent() {
  unsigned int cur_size = buffer.size();
  const unsigned char* data = buffer.data();
  ReadType(data, cur_size);
  msg_id = ReadMsgId(&data, cur_size);
  username = ReadUsername(data, cur_size);
  display_name = ReadDisplayName(data, cur_size);
  secret = ReadSecret(data, cur_size);
}

void UDP_AUTH_Packet::PrintPacket() const {
  io::printAuth(msg_id, username, secret, display_name);
}