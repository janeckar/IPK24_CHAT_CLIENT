/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 27. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#include "../../include/UDP/UDP_JOIN_Packet.h"
#include "../../include/IO.h"

UDP_JOIN_Packet::UDP_JOIN_Packet(unsigned short msgId, const string &channelId, const string &displayName) {
  msg_id = msgId;
  channel_id = channelId;
  display_name = displayName;
}

UDP_JOIN_Packet::UDP_JOIN_Packet(const vector<unsigned char> &new_buffer) {
  buffer = new_buffer;
}

void UDP_JOIN_Packet::WritePacketContent() {
  buffer.clear();
  AppendTypeToBuffer(Packet::Type::JOIN);
  AppendMsgIdToBuffer(msg_id);
  AppendStringToBuffer(channel_id);
  AppendStringToBuffer(display_name);
}

void UDP_JOIN_Packet::ReadPacketContent() {
  unsigned int cur_size = buffer.size();
  const unsigned char* data = buffer.data();
  ReadType(data, cur_size);
  msg_id = ReadMsgId(&data, cur_size);
  channel_id = ReadChannelId(data, cur_size);
  display_name = ReadDisplayName(data, cur_size);
}

Packet::Type UDP_JOIN_Packet::GetPacketType() const {
  return Packet::Type::JOIN;
}

void UDP_JOIN_Packet::PrintPacket() const {
  io::printJoin(msg_id, channel_id, display_name);
}