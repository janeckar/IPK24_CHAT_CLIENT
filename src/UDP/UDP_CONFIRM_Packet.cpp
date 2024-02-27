/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 27. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#include "../../include/UDP/UDP_Packet.h"
#include "../../include/UDP/UDP_CONFIRM_Packet.h"

UDP_CONFIRM_Packet::UDP_CONFIRM_Packet(unsigned short msgId) {
  _msg_id = msgId;
}

UDP_CONFIRM_Packet::UDP_CONFIRM_Packet(const vector<unsigned char> &new_buffer) {
  _buffer = buffer;
}

void UDP_CONFIRM_Packet::WritePacketContent() {
  _buffer.clear();
  AppendTypeToBuffer(Packet::Type::CONFIRM);
  AppendMsgIdToBuffer(msg_id);
}

void UDP_CONFIRM_Packet::ReadPacketContent() {
  unsigned int cur_size = _buffer.size();
  const unsigned char* data = _buffer.data();
  ReadType(data, cur_size);
  _msg_id = ReadMsgId(&data, cur_size);
}