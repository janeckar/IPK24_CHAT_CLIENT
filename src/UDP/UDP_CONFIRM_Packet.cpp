/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 27. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#include "../../include/UDP/UDP_Packet.h"
#include "../../include/UDP/UDP_CONFIRM_Packet.h"
#include "../../include/IO.h"

UDP_CONFIRM_Packet::UDP_CONFIRM_Packet(unsigned short msgId) {
  msg_id = msgId;
}

UDP_CONFIRM_Packet::UDP_CONFIRM_Packet(const vector<unsigned char> &new_buffer) {
  buffer = new_buffer;
}

void UDP_CONFIRM_Packet::WritePacketContent() {
  buffer.clear();
  AppendTypeToBuffer(Packet::Type::CONFIRM);
  AppendMsgIdToBuffer(msg_id);
}

Packet::Type UDP_CONFIRM_Packet::GetPacketType() const {
  return Packet::Type::CONFIRM;
}

void UDP_CONFIRM_Packet::ReadPacketContent() {
  unsigned int cur_size = buffer.size();
  const unsigned char* data = buffer.data();
  ReadType(data, cur_size);
  msg_id = ReadMsgId(&data, cur_size);
}

void UDP_CONFIRM_Packet::PrintPacket() const {
  io::printConfirm(msg_id);
}