/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 22. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#include "../../include/TCP/TCP_Packet.h"
#include "../../include/Str.h"

// private

bool TCP_Packet::ReadType(int & index) {
  msg.at(0)
}

// public

const string & TCP_Packet::GetPacketContent() {
  const string & msg_ref = msg;
  return msg_ref;
}

Packet::Type TCP_Packet::GetPacketType(const string & msg_str) {
  string msg_type = str::getFirstWord(msg_str);
  msg_type = str::toUpper(msg_type);
  return Packet::str_type.count(msg_type)
    ? Packet::str_type.at(msg_type)
    : Packet::Type::UNKNOWN;
}