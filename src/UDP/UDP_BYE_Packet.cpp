/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 27. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#include "../../include/UDP/UDP_BYE_Packet.h"

UDP_BYE_Packet::UDP_BYE_Packet(unsigned short msgId) {
  _msg_id = msgId;
}

UDP_BYE_Packet::UDP_BYE_Packet(const vector<unsigned char> &new_buffer) {
  _buffer = buffer;
}

void UDP_BYE_Packet::WritePacketContent() {
  _buffer.clear();
  AppendTypeToBuffer(Packet::Type::BYE);
  AppendMsgIdToBuffer(msg_id);
}

void UDP_BYE_Packet::ReadPacketContent() {
  unsigned int cur_size = _buffer.size();
  const unsigned char* data = _buffer.data();
  ReadType(data, cur_size);
  _msg_id = ReadMsgId(&data, cur_size);
}