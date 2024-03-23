/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 22. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#include "../../include/TCP/TCP_Packet.h"
#include "../../include/Str.h"

// private

void TCP_Packet::ReadType(int & index) {
  string strType = str::readWordOrCRLF(msg, index);
  auto iterator = str_type.find(strType);
  if(iterator != str_type.end()){
    type = iterator->second;
  } else{
    type = UNKNOWN;
    errors |= E_TYPE;
  }
}

void TCP_Packet::ReadID(int & index) {
  string ID = str::readWordOrCRLF(msg, index);
  if(!str::isUsernameOrChannelId(ID)){
    errors |= E_ID;
  }
  contents.push_back(ID);
}

void TCP_Packet::ReadDName(int & index) {
  string displayName = str::readWordOrCRLF(msg, index);
  if(!str::isDisplayName(displayName)){
    errors |= E_DNAME;
  }
  contents.push_back(displayName);
}

void TCP_Packet::ReadSecret(int & index) {
  string secret = str::readWordOrCRLF(msg, index);
  if(!str::isSecret(secret)){
    errors |= E_SECRET;
  }
  contents.push_back(secret);
}

void TCP_Packet::ReadContent(int & index) {
  string content = str::readWordOrCRLF(msg, index);
  if(!str::isMsgContent(content)){
    errors |= E_CONTENT;
  }
  contents.push_back(content);
}

void TCP_Packet::ReadResult(int &index) {
  string strResult = str::readWordOrCRLF(msg, index);
  if(strResult == OK){
    result = true;
  } else if(strResult == NOK){
    result = false;
  } else{
    errors |= E_RESULT;
  }
}

void TCP_Packet::MatchFormat(int &index, const string & match) {
  string format = str::readWordOrCRLF(msg, index);
  if(format != match){
    errors |= E_FORMAT;
  }
}

void TCP_Packet::MatchAS(int &index) {
  MatchFormat(index, Packet::AS);
}

void TCP_Packet::MatchIs(int &index) {
  MatchFormat(index, Packet::IS);
}

void TCP_Packet::MatchFrom(int &index) {
  MatchFormat(index, Packet::FROM);
}

void TCP_Packet::MatchUsing(int &index) {
  MatchFormat(index, Packet::USING);
}

void TCP_Packet::MatchCRLF(int &index) {
  string crlf = str::readWordOrCRLF(msg, index);
  if(crlf != Packet::CRLF){
    errors |= E_CRLF;
  }
}

void TCP_Packet::ReadAuth(int & index) {
  ReadID(index);
  MatchAS(index);
  ReadDName(index);
  MatchUsing(index);
  ReadSecret(index);
  MatchCRLF(index);
}

void TCP_Packet::ReadJoin(int & index) {
  ReadID(index);
  MatchAS(index);
  ReadDName(index);
  MatchCRLF(index);
}

void TCP_Packet::ReadMsgOrErr(int & index) {
  MatchFrom(index);
  ReadDName(index);
  MatchIs(index);
  ReadContent(index);
  MatchCRLF(index);
}

void TCP_Packet::ReadReply(int & index) {
  ReadResult(index);
  MatchIs(index);
  ReadContent(index);
  MatchCRLF(index);
}



// public

TCP_Packet::TCP_Packet(const std::string &msg) {
  this->msg = msg;
}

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

void TCP_Packet::SetAuth(const std::string & DName, const std::string & Content) {
  contents.clear();
  type = AUTH;
  contents.push_back(DName);
  contents.push_back(Content);
}

void TCP_Packet::SetJoin(const std::string &ID, const std::string &DName) {
  contents.clear();
  type = JOIN;
  contents.push_back(ID);
  contents.push_back(DName);
}

void TCP_Packet::SetMsg(const std::string &DName, const std::string &Msg) {
  contents.clear();
  type = MSG;
  contents.push_back(DName);
  contents.push_back(Msg);
}

void TCP_Packet::SetErr(const std::string &DName, const std::string &ErrMsg) {
  contents.clear();
  type = MSG;
  contents.push_back(DName);
  contents.push_back(ErrMsg);
}

void TCP_Packet::SetReply(bool Result, const std::string &Content) {
  contents.clear();
  type = REPLY;
  result = Result;
  contents.push_back(Content);
}

void TCP_Packet::SetBye() {
  contents.clear();
  type = BYE;
}

void TCP_Packet::WritePacketContent() {

}

void TCP_Packet::ReadPacketContent() {
  int index = 0;
  ReadType(index);
  switch (type){
    case AUTH:
      ReadAuth(index);
      break;
    case JOIN:
      ReadJoin(index);
      break;
    case MSG:
    case ERR:
      ReadMsgOrErr(index);
      break;
    case REPLY:
      ReadReply(index);
      break;
    case BYE:
      break;
    default:
      throw std::logic_error("Unknown message.");
  }
}