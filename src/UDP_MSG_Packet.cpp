/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 25. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#include <iostream>
#include "../include/UDP_MSG_Packet.h"
#include "../include/Output.h"

UDP_MSG_Packet::UDP_MSG_Packet(unsigned short msgId, const string &displayName, const string &msgContents) {
  _msg_id = msgId;
  _display_name = displayName;
  _msg_contents = msgContents;
}

UDP_MSG_Packet::UDP_MSG_Packet(const vector<unsigned char> &new_buffer) {
  _buffer = new_buffer;
}

void UDP_MSG_Packet::WritePacketContent() {
  _buffer.clear();
  AppendTypeToBuffer(Packet::Type::MSG);
  AppendMsgIdToBuffer(msg_id);
  AppendStringToBuffer(display_name);
  AppendStringToBuffer(msg_contents);
}

void UDP_MSG_Packet::ReadPacketContent() {
  unsigned int cur_size = _buffer.size();
  const unsigned char* data = _buffer.data();
  ReadType(data, cur_size);
  _msg_id = ReadMsgId(&data, cur_size);
  _display_name = ReadDisplayName(data, cur_size);
  _msg_contents = ReadMsgContents(data, cur_size);
}

void UDP_MSG_Packet::PrintPacket() {
  output::printMessage(display_name, msg_contents);
  cout << display_name << ": " << msg_contents << endl;
}
