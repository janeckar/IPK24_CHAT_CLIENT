/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 22. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#include <arpa/inet.h>
#include <cstring>
#include "../include/UDP_Packet.h"

// protected

unsigned short UDP_Packet::ReadMsgId(const unsigned char *&buff_ptr, unsigned int &remainder) {
  if(remainder < sizeof(unsigned short)){
    throw std::logic_error("MessageId is not in Packet.");
  }
  auto msgId = ntohs(static_cast<unsigned short>(*buff_ptr));
  buff_ptr += sizeof(unsigned short);
  remainder -= sizeof(unsigned short);
  return msgId;
}

Packet::Type UDP_Packet::ReadType(const unsigned char *&buff_ptr, unsigned int &remainder) {
  if(remainder < sizeof(unsigned char)){
    return Packet::Type::UNKNOWN;
  }
  auto packet_type = static_cast<Type>(*buff_ptr);
  buff_ptr++;
  remainder--;
  return packet_type;
}

string UDP_Packet::ReadString(const unsigned char *&buff_ptr, unsigned int &remainder) {
  if(remainder < 1){
    throw std::logic_error("String is not in Packet.");
  }
  string text;
  unsigned int length = strlen(reinterpret_cast<const char*>(buff_ptr));
  text.resize(length);
  char* dst = text.data();
  memcpy(dst, buff_ptr, length);
  buff_ptr += length + 1;
  remainder -= length + 1;
}

void UDP_Packet::AppendMsgIdToBuffer(unsigned short msgId) {
  unsigned int write_index = buffer.size();
  buffer.resize(write_index + sizeof(unsigned short));
  unsigned char* data_ptr = buffer.data() + write_index;
  msgId = htons(msgId);
  memcpy(data_ptr, &msgId, sizeof(unsigned short));
  std::vector<unsigned char> msgId_bytes;
}

void UDP_Packet::AppendTypeToBuffer(Packet::Type packet_type) {
  buffer.push_back(packet_type);
}

void UDP_Packet::AppendStringToBuffer(std::string str) {
  unsigned int current_size = buffer.size();
  buffer.resize(current_size + str.size());
  std::copy(str.begin(), str.end(), buffer.begin() + current_size);
  buffer.push_back('\0');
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

