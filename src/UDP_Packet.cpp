/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 22. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#include "../include/UDP_Packet.h"
#include "arpa/inet.h"
#include "sys/socket.h"

// protected

Packet::Type UDP_Packet::ReadType(const unsigned char *&buff_ptr, unsigned int &remainder) {
  if(remainder < sizeof(unsigned char)){
    return Packet::Type::UNKNOWN;
  }
  auto packet_type = static_cast<Type>(*buff_ptr);
  buff_ptr++;
  remainder--;
  return packet_type;
}

unsigned short UDP_Packet::ReadMsgId(const unsigned char *&buff_ptr, unsigned int &remainder) {
  if(remainder < sizeof(unsigned short)){
    throw std::logic_error("MessageId is not in Packet.");
  }
  auto msgId = static_cast<unsigned short>(*buff_ptr);
  buff_ptr += sizeof(unsigned short);
  remainder -= sizeof(unsigned short);
  return msgId;
}

// public

const vector<unsigned char> &UDP_Packet::GetPacketContent() {
  const vector<unsigned char> & buffer_ref = buffer;
  return buffer_ref;
}

Packet::Type UDP_Packet::GetPacketType(const vector<unsigned char> &buffer) {
  const unsigned char* data = buffer.data();
  unsigned int size = buffer.size();
  auto packet_type = ReadType(data, size);
  packet_type = type_str.count(packet_type) ? packet_type : UNKNOWN;
  return packet_type;
}

