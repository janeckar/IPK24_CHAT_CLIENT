/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 27. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#include <iostream>
#include "../../include/UDP/UDP_REPLY_Packet.h"
#include "../../include/Output.h"

UDP_REPLY_Packet::UDP_REPLY_Packet(unsigned short msgId, bool result, unsigned short refMsgId,
                                   std::string &msgContents) {
  _msg_id = msgId;
  _result = result;
  _ref_msg_id = refMsgId;
  _msg_contents = msgContents;
}

UDP_REPLY_Packet::UDP_REPLY_Packet(const vector<unsigned char> &new_buffer) {
  _buffer = new_buffer;
}

void UDP_REPLY_Packet::WritePacketContent() {
  _buffer.clear();
  AppendTypeToBuffer(Packet::Type::REPLY);
  AppendMsgIdToBuffer(msg_id);
  AppendBoolToBuffer(result);
  AppendMsgIdToBuffer(ref_msg_id);
  AppendStringToBuffer(msg_contents);

}

void UDP_REPLY_Packet::ReadPacketContent() {
  unsigned int cur_size = _buffer.size();
  const unsigned char* data = _buffer.data();
  ReadType(data, cur_size);
  _msg_id = ReadMsgId(&data, cur_size);
  _result = ReadBool(data, cur_size);
  _ref_msg_id = ReadMsgId(&data, cur_size);
  _msg_contents = ReadMsgContents(data, cur_size);
}

void UDP_REPLY_Packet::PrintPacket() {
  output::printReply(result, msg_contents);
}