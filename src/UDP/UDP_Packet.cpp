/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 22. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#include <arpa/inet.h>
#include <cstring>
#include "../../include/UDP/UDP_Packet.h"
#include "../../include/Str.h"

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

unsigned char UDP_Packet::ReadByte(const unsigned char *&buff_ptr, unsigned int &remainder) {
  if(remainder < sizeof(unsigned char)){
    throw std::logic_error("Byte is not in Packet.");
  }
  unsigned char byte = *buff_ptr;
  buff_ptr++;
  remainder--;
  return byte;
}

// protected

unsigned short UDP_Packet::ReadMsgId(const unsigned char **buff_ptr, unsigned int &remainder) {
  if(remainder < sizeof(unsigned short)){
    errors |= E_MISSING_MSG_ID;
    return 0;
  }
  unsigned short msgId = *reinterpret_cast<const unsigned short*>(*buff_ptr);
  msgId = ntohs(msgId);
  *buff_ptr += sizeof(unsigned short);
  remainder -= sizeof(unsigned short);
  return msgId;
}

Packet::Type UDP_Packet::ReadType(const unsigned char *&buff_ptr, unsigned int &remainder) {
  Type packet_type;
  try {
    packet_type = static_cast<Type>(ReadByte(buff_ptr, remainder));
  }
  catch (const std::logic_error & e){
    return Packet::Type::UNKNOWN;
  }
  return packet_type;
}

bool UDP_Packet::ReadBool(const unsigned char *&buff_ptr, unsigned int &remainder) {
  unsigned char byte;
  try {
    byte = ReadByte(buff_ptr, remainder);
  }
  catch (const std::logic_error & e){
    errors |= E_MISSING_RESULT;
    return false;
  }
  if(byte > 1){
    errors |= E_MISSING_RESULT;
    return false;
  }
  bool value = static_cast<bool>(byte);
  return value;
}

string UDP_Packet::ReadDisplayName(const unsigned char *&buff_ptr, unsigned int &remainder) {
  string displayName;
  try {
    displayName = ReadString(buff_ptr, remainder);
  } catch (const std::logic_error & e){
    errors |= E_MISSING_DISPLAY_NAME;
    return "";
  }
  if(!str::isDisplayName(displayName)){
    errors |= E_MISSING_DISPLAY_NAME;
  }
  return displayName;
}

string UDP_Packet::ReadMsgContents(const unsigned char *&buff_ptr, unsigned int &remainder) {
  string msgContents;
  try {
    msgContents = ReadString(buff_ptr, remainder);
  } catch (const std::logic_error & e){
    errors |= E_MISSING_MSG_CONTENT;
    return "";
  }
  if(!str::isMsgContent(msgContents)){
    errors |= E_MISSING_MSG_CONTENT;
  }
  return msgContents;
}

string UDP_Packet::ReadUsername(const unsigned char *&buff_ptr, unsigned int &remainder) {
  string userName;
  try {
    userName = ReadString(buff_ptr, remainder);
  } catch (const std::logic_error & e){
    errors |= E_MISSING_USERNAME;
    return "";
  }
  if(!str::isUsernameOrChannelId(userName)){
    errors |= E_MISSING_USERNAME;
  }
  return userName;
}

string UDP_Packet::ReadChannelId(const unsigned char *&buff_ptr, unsigned int &remainder) {
  string channelId;
  try{
    channelId = ReadString(buff_ptr, remainder);
  } catch (const std::logic_error & e){
    errors |= E_MISSING_CHANNEL_ID;
    return "";
  }
  if(!str::isUsernameOrChannelId(channelId)){
    errors |= E_MISSING_CHANNEL_ID;
  }
  return channelId;
}

string UDP_Packet::ReadSecret(const unsigned char *&buff_ptr, unsigned int &remainder) {
  string secret;
  try{
    secret = ReadString(buff_ptr, remainder);
  } catch (const std::logic_error & e){
    errors |= E_MISSING_SECRET;
    return "";
  }
  if(!str::isSecret(secret)){
    errors |= E_MISSING_SECRET;
  }
  return secret;
}

void UDP_Packet::AppendMsgIdToBuffer(unsigned short msgId) {
  unsigned int write_index = buffer.size();
  buffer.resize(write_index + sizeof(unsigned short));
  unsigned char* data_ptr = buffer.data() + write_index;
  msgId = htons(msgId);
  *reinterpret_cast<unsigned short *>(data_ptr) = msgId;
}

void UDP_Packet::AppendTypeToBuffer(Packet::Type packet_type) {
  buffer.push_back(packet_type);
}

void UDP_Packet::AppendBoolToBuffer(bool value) {
  buffer.push_back(value);
}

void UDP_Packet::AppendStringToBuffer(std::string str) {
  unsigned int current_size = buffer.size();
  buffer.resize(current_size + str.size());
  std::copy(str.begin(), str.end(), buffer.begin() + current_size);
  buffer.push_back('\0');
}

// public

string UDP_Packet::StrError() const {
  Packet::Type packetType = GetPacketType();
  string strError = "Packet " + Packet::type_str.at(packetType) + " has incorrect or missing";
  uint16_t remaining_errors = errors;
  bool second = false;
  while(remaining_errors != E_NONE){
    if(second){
      strError += ",";
    }
    if(remaining_errors & E_MISSING_MSG_ID) {
      remaining_errors ^= E_MISSING_MSG_ID;
      strError += " msgID";
    } else if(remaining_errors & E_MISSING_USERNAME){
      remaining_errors ^= E_MISSING_USERNAME;
      strError += " username";
    } else if(remaining_errors & E_MISSING_CHANNEL_ID){
      remaining_errors ^= E_MISSING_CHANNEL_ID;
      strError += " channelID";
    } else if(remaining_errors & E_MISSING_DISPLAY_NAME){
      remaining_errors ^= E_MISSING_DISPLAY_NAME;
      strError += " displayName";
    } else if(remaining_errors & E_MISSING_SECRET){
      remaining_errors ^= E_MISSING_SECRET;
      strError += " secret";
    } else if(remaining_errors & E_MISSING_RESULT){
      remaining_errors ^= E_MISSING_RESULT;
      strError += " result";
    } else if(remaining_errors & E_MISSING_MSG_CONTENT){
      remaining_errors ^= E_MISSING_MSG_CONTENT;
      strError += " messageContent";
    }
    second = true;
  }
  return strError;
}

Packet::Type UDP_Packet::GetPacketType(const vector<unsigned char> &buffer) {
  const unsigned char* data = buffer.data();
  unsigned int size = buffer.size();
  auto packet_type = ReadType(data, size);
  packet_type = type_str.count(packet_type) ? packet_type : UNKNOWN;
  return packet_type;
}

Packet::Type UDP_Packet::GetPacketType() const {
  return Packet::GetPacketType();
}

