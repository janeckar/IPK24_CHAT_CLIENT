/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 27. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#include "../../include/UDP/UDP_AUTH_Packet.h"

UDP_AUTH_Packet::UDP_AUTH_Packet(unsigned short msgId, const std::string &userName, const std::string &displayName,
                                 const std::string &secret) {
  _msg_id = msgId;
  _username = userName;
  _display_name = displayName;
  _secret = secret;
}

UDP_AUTH_Packet::UDP_AUTH_Packet(const vector<unsigned char> &new_buffer) {
  _buffer = new_buffer;
}

void UDP_AUTH_Packet::WritePacketContent() {
  _buffer.clear();
  AppendTypeToBuffer(Packet::Type::AUTH);
  AppendMsgIdToBuffer(msg_id);
  AppendStringToBuffer(username);
  AppendStringToBuffer(display_name);
  AppendStringToBuffer(secret);
}

void UDP_AUTH_Packet::ReadPacketContent() {
  unsigned int cur_size = _buffer.size();
  const unsigned char* data = _buffer.data();
  ReadType(data, cur_size);
  _msg_id = ReadMsgId(&data, cur_size);
  _username = ReadUsername(data, cur_size);
  _display_name = ReadDisplayName(data, cur_size);
  _secret = ReadSecret(data, cur_size);
}