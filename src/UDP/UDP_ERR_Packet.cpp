/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 27. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#include "../../include/UDP/UDP_ERR_Packet.h"
#include "../../include/Output.h"

UDP_ERR_Packet::UDP_ERR_Packet(unsigned short msgId, const string &displayName, const string &msgContents) {
  _msg_id = msgId;
  _display_name = displayName;
  _msg_contents = msgContents;
}

UDP_ERR_Packet::UDP_ERR_Packet(const vector<unsigned char> &new_buffer) {
  _buffer = new_buffer;
}

void UDP_ERR_Packet::WritePacketContent() {
  _buffer.clear();
  AppendTypeToBuffer(Packet::Type::ERR);
  AppendMsgIdToBuffer(msg_id);
  AppendStringToBuffer(display_name);
  AppendStringToBuffer(msg_contents);
}

void UDP_ERR_Packet::ReadPacketContent() {
  unsigned int cur_size = _buffer.size();
  const unsigned char* data = _buffer.data();
  ReadType(data, cur_size);
  _msg_id = ReadMsgId(&data, cur_size);
  _display_name = ReadDisplayName(data, cur_size);
  _msg_contents = ReadMsgContents(data, cur_size);
}

void UDP_ERR_Packet::PrintPacket() {
  output::printIncomingError(display_name, msg_contents);
}