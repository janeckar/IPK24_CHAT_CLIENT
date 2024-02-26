/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 22. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#include <arpa/inet.h>
#include <cstring>
#include "../include/UDP_Packet.h"

// private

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
  return text;
}

// protected

unsigned short UDP_Packet::ReadMsgId(const unsigned char **buff_ptr, unsigned int &remainder) {
  if(remainder < sizeof(unsigned short)){
    throw std::logic_error("MessageId is not in Packet.");
  }
  unsigned short msgId = *reinterpret_cast<const unsigned short*>(*buff_ptr);
  msgId = ntohs(msgId);
  *buff_ptr += sizeof(unsigned short);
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

string UDP_Packet::ReadDisplayName(const unsigned char *&buff_ptr, unsigned int &remainder) {
  string displayName = ReadString(buff_ptr, remainder);
  if(false){ // TODO
    throw std::logic_error("Display name is not in right format.");
  }
  return displayName;
}

string UDP_Packet::ReadMsgContents(const unsigned char *&buff_ptr, unsigned int &remainder) {
  string msgContents = ReadString(buff_ptr, remainder);
  if(false){ // TODO
    throw std::logic_error("Msg Content is not in right format.");
  }
  return msgContents;
}

string UDP_Packet::ReadUsername(const unsigned char *&buff_ptr, unsigned int &remainder) {
  string userName = ReadString(buff_ptr, remainder);
  if(false){ // TODO
    throw std::logic_error("Username is not in right format.");
  }
  return userName;
}

string UDP_Packet::ReadChannelId(const unsigned char *&buff_ptr, unsigned int &remainder) {
  string channelId = ReadString(buff_ptr, remainder);
  if(false){ // TODO
    throw std::logic_error("Channel ID is not in right format.");
  }
  return channelId;
}

string UDP_Packet::ReadSecret(const unsigned char *&buff_ptr, unsigned int &remainder) {
  string secret = ReadString(buff_ptr, remainder);
  if(false){ // TODO
    throw std::logic_error("Secret is not in right format.");
  }
  return secret;
}

void UDP_Packet::AppendMsgIdToBuffer(unsigned short msgId) {
  unsigned int write_index = _buffer.size();
  _buffer.resize(write_index + sizeof(unsigned short));
  unsigned char* data_ptr = _buffer.data() + write_index;
  msgId = htons(msgId);
  *reinterpret_cast<unsigned short *>(data_ptr) = msgId;
}

void UDP_Packet::AppendTypeToBuffer(Packet::Type packet_type) {
  _buffer.push_back(packet_type);
}

void UDP_Packet::AppendStringToBuffer(std::string str) {
  unsigned int current_size = _buffer.size();
  _buffer.resize(current_size + str.size());
  std::copy(str.begin(), str.end(), _buffer.begin() + current_size);
  _buffer.push_back('\0');
}

// public

const vector<unsigned char> &UDP_Packet::GetPacketContent() {
  const vector<unsigned char> & buffer_ref = _buffer;
  return buffer_ref;
}

Packet::Type UDP_Packet::GetPacketType(const vector<unsigned char> &buffer) {
  const unsigned char* data = buffer.data();
  unsigned int size = buffer.size();
  auto packet_type = ReadType(data, size);
  packet_type = type_str.count(packet_type) ? packet_type : UNKNOWN;
  return packet_type;
}

