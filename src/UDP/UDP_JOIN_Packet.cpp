/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 27. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#include "../../include/UDP/UDP_JOIN_Packet.h"

UDP_JOIN_Packet::UDP_JOIN_Packet(unsigned short msgId, const string &channelId, const string &displayName) {
  _msg_id = msgId;
  _channel_id = channelId;
  _display_name = displayName;
}

UDP_JOIN_Packet::UDP_JOIN_Packet(const vector<unsigned char> &new_buffer) {
  _buffer = new_buffer;
}

void UDP_JOIN_Packet::WritePacketContent() {
  _buffer.clear();
  AppendTypeToBuffer(Packet::Type::JOIN);
  AppendMsgIdToBuffer(msg_id);
  AppendStringToBuffer(channel_id);
  AppendStringToBuffer(display_name);
}

void UDP_JOIN_Packet::ReadPacketContent() {
  unsigned int cur_size = _buffer.size();
  const unsigned char* data = _buffer.data();
  ReadType(data, cur_size);
  _msg_id = ReadMsgId(&data, cur_size);
  _channel_id = ReadChannelId(data, cur_size);
  _display_name = ReadDisplayName(data, cur_size);
}