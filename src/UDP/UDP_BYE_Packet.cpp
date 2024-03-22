/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 27. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#include "../../include/UDP/UDP_BYE_Packet.h"
#include "../../include/IO.h"

UDP_BYE_Packet::UDP_BYE_Packet(unsigned short msgId) {
  msg_id = msgId;
}

UDP_BYE_Packet::UDP_BYE_Packet(const vector<unsigned char> &new_buffer) {
  buffer = new_buffer;
}

void UDP_BYE_Packet::WritePacketContent() {
  buffer.clear();
  AppendTypeToBuffer(Packet::Type::BYE);
  AppendMsgIdToBuffer(msg_id);
}

Packet::Type UDP_BYE_Packet::GetPacketType() const {
  return Packet::Type::BYE;
}

void UDP_BYE_Packet::ReadPacketContent() {
  unsigned int cur_size = buffer.size();
  const unsigned char* data = buffer.data();
  ReadType(data, cur_size);
  msg_id = ReadMsgId(&data, cur_size);
}

void UDP_BYE_Packet::PrintPacket() const {
  io::printBye(msg_id);
}